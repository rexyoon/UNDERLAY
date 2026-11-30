#include <windows.h>

#include <spdlog/spdlog.h>

#include <exception>

#include "app/App.h"
#include "app/SingleInstance.h"
#include "core/Log.h"
#include "desktop/LayoutDetector.h"
#include "desktop/Win32WindowTree.h"
#include "monitor/MonitorManager.h"

namespace{
    // App은 이 함수 안에서만 산다: 돌아오기 전에 소멸자가 트레이 제거·바탕화면 복구를 끝낸다
    int RunApp(HINSTANCE instance){
        underlay::app::App app(instance);
        return app.Run();
    }

}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int){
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
        underlay::monitor::MonitorManager monitors;  // 단위 3 진단용. 단위 4부터는 App이 들고 있는다
        monitors.Refresh();
        monitors.LogMonitors();
        const int exitCode = RunApp(instance);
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