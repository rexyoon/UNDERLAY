#include "app/App.h"

#include <spdlog/spdlog.h>

#include <exception>
#include <stdexcept>
#include <utility>

#include "app/SingleInstance.h"
#include "core/Paths.h"
#include "core/StringConvert.h"
#include "monitor/VirtualScreen.h"
#include "resource.h"

namespace underlay::app {

App::App(HINSTANCE instance, render::Pacing pacing)
    : instance_(instance),
      taskbarCreated_(RegisterWindowMessageW(L"TaskbarCreated")),
      activate_(SingleInstance::ActivateMessage()),
      pacing_(pacing) {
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

    LoadWallpapers();
    WatchCurrentWallpaper();
    if (!Reattach()) {
        throw std::runtime_error("desktop attach failed (window tree is in the log)");
    }
    SetTimer(control_.get(), kHealthTimer, kHealthIntervalMs, nullptr);
}

App::~App() {
    KillTimer(control_.get(), kHealthTimer);
    KillTimer(control_.get(), kDisplayTimer);
    KillTimer(control_.get(), kReloadTimer);
    watcher_.reset();  // 감시 스레드를 멈춘다 (제어 창보다 먼저)
    tray_.reset();
    renderer_.reset();  // 렌더 스레드를 먼저 멈춘다: 스왑체인이 창을 빌려 쓰고 있다
    attached_.clear();  // 모니터마다 바탕화면 복구 → 창 닫기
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
    renderer_.reset();  // 렌더 스레드부터 멈춘 뒤(join)
    attached_.clear();  // 옛 창들을 복구·정리한다
    monitors_.Refresh();
    monitors_.LogMonitors();
    bool allAttached = true;
    for (const monitor::MonitorInfo& info : monitors_.Monitors()) {
        AttachedMonitor attached;
        attached.window = std::make_unique<monitor::MonitorWindow>(instance_, info);
        const RECT screen{info.bounds.left, info.bounds.top, info.bounds.right, info.bounds.bottom};
        attached.host = std::make_unique<desktop::DesktopHost>(attached.window->Handle(), screen);
        allAttached = attached.host->Attach() && allAttached;
        attached_.push_back(std::move(attached));  // unique_ptr 두 개를 옮긴다 (복사는 안 된다)
    }
    StartRenderer();
    return allAttached && !attached_.empty();
}

void App::StartRenderer() {
    std::vector<render::AddTarget> targets;
    for (const AttachedMonitor& attached : attached_) {
        const monitor::MonitorInfo& info = attached.window->Monitor();
        targets.push_back({attached.window->Handle(), info.bounds, info.primary});
    }
    renderer_ = std::make_unique<render::RenderThread>(std::move(targets), CurrentWallpaper(), pacing_);
    if (paused_) {
        renderer_->Push(render::SetPaused{true});  // 다시 붙인 뒤에도 일시정지 상태를 이어 간다
    }
}

bool App::ReattachIfMonitorsChanged() {
    // 배경 복구가 보내는 WM_SETTINGCHANGE처럼 모니터와 상관없는 알림이 대부분이다 → 목록을 비교해서 거른다
    const std::vector<monitor::MonitorInfo> before = monitors_.Monitors();  // 비교용 복사본
    if (!monitors_.Refresh()) {
        return false;
    }
    const monitor::MonitorChanges changes = monitor::DiffMonitors(before, monitors_.Monitors());
    spdlog::info("monitors changed: {} added, {} removed, {} changed - reattaching", changes.added.size(),
                 changes.removed.size(), changes.changed.size());
    Reattach();
    return true;
}

void App::LoadWallpapers() {
    const std::filesystem::path root = core::WallpaperDir();
    library::LoadReport report = library::LoadPackages(root);
    for (const std::string& reason : report.skipped) {
        spdlog::warn("wallpaper skipped: {}", reason);
    }
    packages_ = std::move(report.packages);
    current_ = 0;
    spdlog::info("wallpapers: {} packages in {}", packages_.size(),
                 core::HideUserProfile(core::WideToUtf8(root.wstring())));
}

std::optional<render::LoadWallpaper> App::CurrentWallpaper() const {
    if (packages_.empty()) {
        return std::nullopt;
    }
    const library::LoadedPackage& loaded = packages_[current_];
    return render::LoadWallpaper{loaded.folder, loaded.package};
}

void App::ShowNextWallpaper() {
    if (packages_.empty() || !renderer_) {
        spdlog::info("next wallpaper: no packages to switch to");
        return;
    }
    current_ = (current_ + 1) % packages_.size();  // 마지막 다음은 처음으로
    spdlog::info("next wallpaper: '{}' ({}/{})", packages_[current_].package.title, current_ + 1, packages_.size());
    renderer_->Push(*CurrentWallpaper());  // 렌더 스레드에는 명령으로만 알린다
    WatchCurrentWallpaper();
}

void App::WatchCurrentWallpaper() {
    watcher_.reset();  // 옛 폴더 감시부터 멈춘다 (스레드 join)
    if (packages_.empty()) {
        return;
    }
    const std::filesystem::path& folder = packages_[current_].folder;
    try {
        watcher_ = std::make_unique<core::FileWatcher>(folder, control_.get(), kFileChangedMessage);
        spdlog::info("hot reload: watching {}", core::HideUserProfile(core::WideToUtf8(folder.wstring())));
    } catch (const std::exception& e) {
        spdlog::warn("hot reload off: {}", e.what());  // 감시가 안 돼도 배경은 그대로 돈다
    }
}

bool App::AllHealthy() const {
    for (const AttachedMonitor& attached : attached_) {
        if (!attached.host->IsHealthy()) {
            return false;
        }
    }
    return true;
}

} 