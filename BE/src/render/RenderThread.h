#pragma once
#include <thread>
#include <vector>
#include "core/CommandQueue.h"
#include "render/RenderCommand.h"

namespace underlay::render {
class RenderThread {
public:
    RenderThread(std::vector<AddTarget> targets, Pacing pacing);
    ~RenderThread();                                      
    RenderThread(const RenderThread&) = delete;
    RenderThread& operator=(const RenderThread&) = delete;
    void Push(RenderCommand command);
private:
    void Run(std::vector<AddTarget> targets, Pacing pacing);
    core::CommandQueue<RenderCommand> queue_;
    std::thread thread_; 
};

}  