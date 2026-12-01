#include "render/RenderThread.h"
#include <spdlog/spdlog.h>
#include <chrono>
#include <cmath>
#include <exception>
#include <optional>
#include <utility>
#include "render/Device.h"
#include "render/SwapTarget.h"

namespace underlay::render {
	namespace {
using Clock = std::chrono::steady_clock;
constexpr auto kFrameTime = std::chrono::microseconds(1'000'000 / 60); 
constexpr auto kPausedWait = std::chrono::milliseconds(1000);
constexpr auto kFpsLogInterval = std::chrono::seconds(5);

void ColorAt(double seconds, size_t index, float out[4]) {
	const double phase = seconds * 0.5 + static_cast<double>(index)* 2.0;
    out[0] = static_cast<float>(0.5 + 0.5 * std::sin(phase));
    out[1] = static_cast<float>(0.5 + 0.5 * std::sin(phase + 2.1));
    out[2] = static_cast<float>(0.5 + 0.5 * std::sin(phase + 4.2));
    out[3] = 1.0f;
}
	}  // namespace
RenderThread::RenderThread(std::vector<AddTarget> targets) : thread_(&RenderThread::Run, this, std::move(targets)){}
RenderThread::~RenderThread() {
    queue_.Push(Stop{});
    thread_.join();
}
void RenderThread::Push(RenderCommand command) { queue_.Push(std::move(command)); }
void RenderThread::Run(std::vector<AddTarget> initial) {
    try {
        Device device;
        std::vector<SwapTarget> targets;
        const auto addTarget = [&](const AddTarget& t) {
            targets.emplace_back(device.Get(), t.window, t.width, t.height);
            };
        for (const AddTarget& t : initial) {
            addTarget(t);
        }
        spdlog::info("render: thread started, {} targets", targets.size());
        bool paused = false;
        bool running = true;
        const Clock::time_point start = Clock::now();
        Clock::time_point nextFrame = start;
        Clock::time_point fpsSince = start;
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
                float color[4];
                ColorAt(seconds, i, color);
                targets[i].Clear(device.Context(), color);
                targets[i].Present(0);
            }
            nextFrame += kFrameTime;
            std::this_thread::sleep_until(nextFrame);
            if (Clock::now() - nextFrame > kFrameTime) {
                nextFrame = Clock::now();
            }
            ++frames;
            if (Clock::now() - fpsSince >= kFpsLogInterval) {
                spdlog::info("render: {:.1f} fps", frames / std::chrono::duration<double>(Clock::now() - fpsSince).count());
                fpsSince = Clock::now();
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