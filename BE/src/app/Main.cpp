#include <windows.h>

#include <spdlog/spdlog.h>

#include <exception>
#include <string_view>

#include "app/App.h"
#include "app/SingleInstance.h"
#include "core/Log.h"
#include "desktop/LayoutDetector.h"
#include "desktop/Win32WindowTree.h"

namespace{
    // App은 이 함수 안에서만 산다: 돌아오기 전에 소멸자가 트레이 제거·바탕화면 복구를 끝낸다
    int RunApp(HINSTANCE instance, underlay::render::Pacing pacing){
        underlay::app::App app(instance, pacing);
        return app.Run();
    }

    // 실행 인자 --pacing=timer|vsync|primary (Phase 2 측정용). 없거나 모르는 값이면 timer
    underlay::render::Pacing ParsePacing(std::wstring_view commandLine) {
        using underlay::render::Pacing;
        constexpr std::wstring_view kKey = L"--pacing=";
        const size_t at = commandLine.find(kKey);
        if (at == std::wstring_view::npos) {
            return Pacing::kTimer;
        }
        const std::wstring_view value = commandLine.substr(at + kKey.size());
        if (value.starts_with(L"vsync")) {
            return Pacing::kVsync;
        }
        if (value.starts_with(L"primary")) {
            return Pacing::kPrimary;
        }
        return Pacing::kTimer;
    }

}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR commandLine, int){
    try{
        underlay::core::InitLog();
        spdlog::info("UNDERLAY starting");
        const underlay::app::SingleInstance single;  // wWinMain이 끝날 때까지 뮤텍스를 쥔다
        if (!single.IsFirst()) {
            spdlog::info("already running: notified the existing instance, exiting");
            single.NotifyExisting();
            underlay::core::ShutdownLog();
            return 0;
        }
        const underlay::desktop::Win32WindowTree tree;
        spdlog::info("desktop layout: {}", underlay::desktop::ToString(underlay::desktop::DetectLayout(tree)));
        underlay::desktop::LogDesktopWindowTree();
        const underlay::render::Pacing pacing = ParsePacing(commandLine);
        spdlog::info("frame pacing: {}", underlay::render::ToString(pacing));
        const int exitCode = RunApp(instance, pacing);
        spdlog::info("UNDERLAY exiting (code{})", exitCode);
        underlay::core::ShutdownLog();
        return exitCode;
    }catch (const std::exception& e){
        spdlog::critical("fatal: {}", e.what());
        underlay::core::ShutdownLog();
   MessageBoxW(nullptr, L"UNDERLAY failed to start. See the log file.", L"UNDERLAY", MB_ICONERROR | MB_OK);
   return 1;
    }
}