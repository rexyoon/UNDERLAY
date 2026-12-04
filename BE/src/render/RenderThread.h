#pragma once
#include <optional>
#include <thread>
#include <vector>
#include "core/CommandQueue.h"
#include "render/RenderCommand.h"

namespace underlay::render {
class RenderThread {
public:
    // wallpaper가 비어 있으면 엔진 기본 배경(테스트 패턴)으로 시작한다
    RenderThread(std::vector<AddTarget> targets, std::optional<LoadWallpaper> wallpaper, Pacing pacing);
    ~RenderThread();                                      
    RenderThread(const RenderThread&) = delete;
    RenderThread& operator=(const RenderThread&) = delete;
    void Push(RenderCommand command);
private:
    void Run(std::vector<AddTarget> targets, std::optional<LoadWallpaper> wallpaper, Pacing pacing);
    core::CommandQueue<RenderCommand> queue_;
    std::thread thread_; 
};

}  