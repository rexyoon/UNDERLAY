#include "app/App.h"

#include <spdlog/spdlog.h>

#include <stdexcept>

#include "app/SingleInstance.h"
#include "resource.h"

namespace underlay::app {

App::App(HINSTANCE instance)
    : instance_(instance),
      taskbarCreated_(RegisterWindowMessageW(L"TaskbarCreated")),
      activate_(SingleInstance::ActivateMessage()) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = &App::WndProc;
    wc.hInstance = instance_;
    wc.lpszClassName = kControlClass;
    if (RegisterClassExW(&wc) == 0) {
        throw std::runtime_error("RegisterClassExW (control) failed");
    }
    control_.reset(CreateWindowExW(WS_EX_TOOLWINDOW, kControlClass, L"UNDERLAY control", WS_POPUP, 0, 0, 0, 0, nullptr,
                                   nullptr, instance_, this));
    if (!control_) {
        throw std::runtime_error("CreateWindowExW (control) failed");
    }

    icon_.reset(static_cast<HICON>(LoadImageW(instance_, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                                              GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0)));
    tray_ = std::make_unique<TrayIcon>(control_.get(), kTrayMessage, icon_.get());
    tray_->Add();

    if (!Reattach()) {
        throw std::runtime_error("desktop attach failed (window tree is in the log)");
    }
    SetTimer(control_.get(), kHealthTimer, kHealthIntervalMs, nullptr);
}

App::~App() {
    KillTimer(control_.get(), kHealthTimer);
    tray_.reset();
    host_.reset();
    wallpaper_.reset();
    control_.reset();
    UnregisterClassW(kControlClass, instance_);
}

int App::Run() {
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}

bool App::Reattach() {
    host_.reset();
    wallpaper_.reset();
    wallpaper_ = std::make_unique<MainWindow>(instance_);
    host_ = std::make_unique<desktop::DesktopHost>(wallpaper_->Handle());
    return host_->Attach();
}

} 