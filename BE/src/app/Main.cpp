#include <windows.h>

#include <spdlog/spdlog.h>

#include <exception>
#include <stdexcept>

#include "app/MainWindow.h"
#include "core/Log.h"
#include "desktop/DesktopHost.h"
#include "desktop/LayoutDetector.h"
#include "desktop/Win32WindowTree.h"

namespace{
    // 단위 4 임시 연결: 단위 5에서 App으로 옮긴다
    int RunApp(HINSTANCE instance){
        underlay::app::MainWindow window(instance);
        underlay::desktop::DesktopHost host(window.Handle());  // window보다 늦게 생기고 먼저 사라진다
        if (!host.Attach()) {
            throw std::runtime_error("desktop attach failed (window tree is in the log)");
        }
        MSG msg{};
        while(GetMessage(&msg, nullptr, 0, 0) > 0){
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return static_cast<int>(msg.wParam);
    }

}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int){
    try{
        underlay::core::InitLog();
        spdlog::info("UNDERLAY starting");
        const underlay::desktop::Win32WindowTree tree;
        spdlog::info("desktop layout: {}", underlay::desktop::ToString(underlay::desktop::DetectLayout(tree)));
        underlay::desktop::LogDesktopWindowTree();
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