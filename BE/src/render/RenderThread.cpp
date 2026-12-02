#include "render/RenderThread.h"
#include <spdlog/spdlog.h>
#include <chrono>
#include <exception>
#include <optional>
#include <utility>
#include "core/Paths.h"
#include "render/Device.h"
#include "render/FullscreenPass.h"
#include "render/SwapTarget.h"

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
	}  // namespace
RenderThread::RenderThread(std::vector<AddTarget> targets, Pacing pacing)
    : thread_(&RenderThread::Run, this, std::move(targets), pacing) {}
RenderThread::~RenderThread() {
    queue_.Push(Stop{});
    thread_.join();
}
void RenderThread::Push(RenderCommand command) { queue_.Push(std::move(command)); }
void RenderThread::Run(std::vector<AddTarget> initial, Pacing pacing) {
    try {
        Device device;
        const std::filesystem::path shaders = core::ShaderDir();
        FullscreenPass pass(device.Get(), shaders / L"fullscreen_vs.hlsl", shaders / L"test_pattern_ps.hlsl");
        spdlog::info("render: shaders compiled");
        std::vector<SwapTarget> targets;
        size_t primary = 0;  // 주 모니터의 targets 번호
        const auto addTarget = [&](const AddTarget& t) {
            if (t.primary) {
                primary = targets.size();
            }
            targets.emplace_back(device.Get(), t.window, t.width, t.height);
            };
        for (const AddTarget& t : initial) {
            addTarget(t);
        }
        spdlog::info("render: thread started, {} targets, pacing {}", targets.size(), ToString(pacing));
        bool paused = false;
        bool running = true;
        const Clock::time_point start = Clock::now();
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
                    nextFrame = fpsSince = Clock::now();
                    cpuSince = ProcessCpuSeconds();
                    frames = 0;
                    spdlog::info("render: {}", paused ? "paused" : "resumed");
                }
                else {
                    running = false;
                }
            }
            if (!running || paused) {
                continue;
            }
            const double seconds = std::chrono::duration<double>(Clock::now() - start).count();
            for (size_t i = 0; i < targets.size(); ++i) {
                pass.Draw(device.Context(), targets[i].Target(), targets[i].Width(), targets[i].Height(),
                          static_cast<float>(seconds), static_cast<UINT>(i));
                // Present(1) = 다음 수직 동기까지 기다렸다가 화면에 낸다 (그 모니터의 주사율로 박자가 맞는다)
                const bool waitVsync = pacing == Pacing::kVsync || (pacing == Pacing::kPrimary && i == primary);
                targets[i].Present(waitVsync ? 1 : 0);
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
        targets.clear();
        spdlog::info("render: thread stopped");
    }
    catch (const std::exception& e) {
        spdlog::error("render: thread failed: {}", e.what());
    }
}
}