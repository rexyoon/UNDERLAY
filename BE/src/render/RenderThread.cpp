#include "render/RenderThread.h"
#include <spdlog/spdlog.h>
#include <chrono>
#include <exception>
#include <memory>
#include <optional>
#include <utility>
#include "core/Paths.h"
#include "monitor/VirtualScreen.h"
#include "render/DebugOverlay.h"
#include "render/Device.h"
#include "render/FullscreenPass.h"
#include "render/SwapTarget.h"
#include "wallpaper/ShaderWallpaper.h"

namespace underlay::render {
	namespace {
using Clock = std::chrono::steady_clock;
constexpr auto kFrameTime = std::chrono::microseconds(1'000'000 / 60); 
constexpr auto kPausedWait = std::chrono::milliseconds(1000);
constexpr auto kFpsLogInterval = std::chrono::seconds(5);

// 이 프로세스가 지금까지 쓴 CPU 시간(커널 + 사용자, 모든 스레드). FILETIME은 100ns 단위
double ProcessCpuSeconds() {
    FILETIME created{};
    FILETIME exited{};
    FILETIME kernel{};
    FILETIME user{};
    GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user);
    const auto toSeconds = [](const FILETIME& t) {
        return static_cast<double>((static_cast<unsigned long long>(t.dwHighDateTime) << 32) | t.dwLowDateTime) / 1e7;
    };
    return toSeconds(kernel) + toSeconds(user);
}

// 모니터 하나: 스왑체인 + 화면 좌표 + 그 위의 배경 (배경의 주인은 이 Screen)
struct Screen {
    SwapTarget swap;
    monitor::Rect bounds;
    std::unique_ptr<wallpaper::IWallpaper> wallpaper;
};

// 패키지가 하나도 없을 때 보여 줄 엔진 기본 배경 (shaders\test_pattern_ps.hlsl)
LoadWallpaper TestPattern() {
    LoadWallpaper load;
    load.folder = core::ShaderDir();
    load.package.format = 1;
    load.package.title = "test pattern";
    load.package.entry = "test_pattern_ps.hlsl";
    return load;
}
	}  // namespace
RenderThread::RenderThread(std::vector<AddTarget> targets, std::optional<LoadWallpaper> wallpaper, Pacing pacing)
    : thread_(&RenderThread::Run, this, std::move(targets), std::move(wallpaper), pacing) {}
RenderThread::~RenderThread() {
    queue_.Push(Stop{});
    thread_.join();
}
void RenderThread::Push(RenderCommand command) { queue_.Push(std::move(command)); }
void RenderThread::Run(std::vector<AddTarget> initial, std::optional<LoadWallpaper> wallpaper, Pacing pacing) {
    try {
        Device device;
        const std::filesystem::path shaders = core::ShaderDir();
        const FullscreenPass pass(device.Get(), shaders / L"fullscreen_vs.hlsl");
        const wallpaper::RenderContext context{device.Get(), device.Context(), &pass, shaders};
        DebugOverlay overlay(device.Get(), device.Context());  // 장치보다 뒤에 선언 = 장치보다 먼저 사라진다
        LoadWallpaper current = wallpaper ? std::move(*wallpaper) : TestPattern();
        std::vector<Screen> screens;
        size_t primary = 0;  // 주 모니터의 screens 번호
        // 모니터마다 같은 패키지를 불러오니 결과(오류 문구)도 같다 → 첫 모니터 것만 로그로
        const auto logResult = [&] {
            const std::string error = screens.empty() ? std::string() : screens.front().wallpaper->Error();
            if (error.empty()) {
                spdlog::info("render: wallpaper '{}' loaded", current.package.title);
            } else {
                spdlog::error("render: wallpaper '{}' failed, keeping the previous image:\n{}", current.package.title,
                              error);
            }
        };
        const auto loadAll = [&] {
            for (Screen& s : screens) {
                s.wallpaper->Load(current.package, current.folder, context);
            }
            logResult();
        };
        const auto addTarget = [&](const AddTarget& t) {
            if (t.primary) {
                primary = screens.size();
            }
            const UINT width = static_cast<UINT>(t.bounds.Width());
            const UINT height = static_cast<UINT>(t.bounds.Height());
            Screen screen{SwapTarget(device.Get(), t.window, width, height), t.bounds,
                          std::make_unique<wallpaper::ShaderWallpaper>()};
            screen.wallpaper->Resize(width, height);
            screen.wallpaper->Load(current.package, current.folder, context);
            screens.push_back(std::move(screen));
            };
        for (const AddTarget& t : initial) {
            addTarget(t);
        }
        logResult();
        spdlog::info("render: thread started, {} targets, pacing {}", screens.size(), ToString(pacing));
        bool paused = false;
        bool running = true;
        const Clock::time_point start = Clock::now();
        Clock::time_point lastFrame = start;  // 일시정지 동안은 시간을 쌓지 않는다
        double seconds = 0.0;
        POINT cursor{};  // 잠금 화면에서는 GetCursorPos가 실패한다 → 마지막 값을 쓴다
        Clock::time_point nextFrame = start;
        Clock::time_point fpsSince = start;
        double cpuSince = ProcessCpuSeconds();
        int frames = 0;
        while (running) {
            std::vector<RenderCommand> commands = queue_.DrainAll();
            if (paused && commands.empty()) {
                if (std::optional<RenderCommand> next = queue_.WaitPop(kPausedWait)) {
                    commands.push_back(std::move(*next));
                }
            }
            for (const RenderCommand& command : commands) {
                if (const auto* add = std::get_if<AddTarget>(&command)) {
                    addTarget(*add);
                }
                else if (const auto* pause = std::get_if<SetPaused>(&command)) {
                    paused = pause->paused;
                    nextFrame = fpsSince = lastFrame = Clock::now();
                    cpuSince = ProcessCpuSeconds();
                    frames = 0;
                    for (Screen& s : screens) {
                        s.wallpaper->SetPaused(paused);
                    }
                    spdlog::info("render: {}", paused ? "paused" : "resumed");
                }
                else if (const auto* load = std::get_if<LoadWallpaper>(&command)) {
                    current = *load;
                    loadAll();
                }
                else if (std::holds_alternative<ReloadWallpaper>(command)) {
                    loadAll();
                }
                else {
                    running = false;
                }
            }
            if (!running || paused) {
                continue;
            }
            const Clock::time_point now = Clock::now();
            const double delta = std::chrono::duration<double>(now - lastFrame).count();
            lastFrame = now;
            seconds += delta;
            GetCursorPos(&cursor);  // 실패하면 cursor는 그대로 (마지막 값)
            wallpaper::FrameInput input;
            input.seconds = static_cast<float>(seconds);
            input.deltaSeconds = static_cast<float>(delta);
            for (size_t i = 0; i < screens.size(); ++i) {
                Screen& s = screens[i];
                const monitor::Uv uv = monitor::CursorToMonitorUv(cursor.x, cursor.y, s.bounds);
                input.cursorU = uv.u;
                input.cursorV = uv.v;
                s.wallpaper->Update(input);
                s.wallpaper->Draw(s.swap.Target());
                if (i == primary) {  // 오류 상자는 주 모니터에만 (모든 모니터의 오류가 같다)
                    overlay.Draw(s.swap.Target(), s.swap.Width(), s.swap.Height(), current.package.title,
                                 s.wallpaper->Error(), input.deltaSeconds);
                }
                // Present(1) = 다음 수직 동기까지 기다렸다가 화면에 낸다 (그 모니터의 주사율로 박자가 맞는다)
                const bool waitVsync = pacing == Pacing::kVsync || (pacing == Pacing::kPrimary && i == primary);
                s.swap.Present(waitVsync ? 1 : 0);
            }
            if (pacing == Pacing::kTimer) {
                nextFrame += kFrameTime;
                std::this_thread::sleep_until(nextFrame);
                if (Clock::now() - nextFrame > kFrameTime) {
                    nextFrame = Clock::now();
                }
            }
            ++frames;
            if (Clock::now() - fpsSince >= kFpsLogInterval) {
                const double wall = std::chrono::duration<double>(Clock::now() - fpsSince).count();
                const double cpu = ProcessCpuSeconds();
                // cpu는 "코어 하나의 몇 %" (100% = 코어 하나를 꽉 채움)
                spdlog::info("render: {:.1f} fps, cpu {:.1f}%", frames / wall, (cpu - cpuSince) / wall * 100.0);
                fpsSince = Clock::now();
                cpuSince = cpu;
                frames = 0;
            }
        }
        screens.clear();  // 배경·스왑체인을 장치보다 먼저 놓는다 (Device 소멸자가 남은 객체를 보고한다)
        spdlog::info("render: thread stopped");
    }
    catch (const std::exception& e) {
        spdlog::error("render: thread failed: {}", e.what());
    }
}
}