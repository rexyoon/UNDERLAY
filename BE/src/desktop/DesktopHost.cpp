#include "desktop/DesktopHost.h"
#include <spdlog/spdlog.h>
#include <cstdint>
#include <optional>
#include "desktop/Win32WindowTree.h"

namespace underlay::desktop {
namespace {
constexpr UINT kSpawnWorkerW = 0x052C;

}  

RECT DesktopHost::PrimaryMonitorRect() {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    GetMonitorInfoW(MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY), &info);
    return info.rcMonitor;
}

DesktopHost::DesktopHost(HWND window) : window_(window) {
    wchar_t path[MAX_PATH] = {};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0);
    wallpaper_ = path;
}

DesktopHost::~DesktopHost() { Detach(); }
bool DesktopHost::Attach() {
    const Win32WindowTree tree;
    const std::optional<WindowRef> progman = tree.FindTopLevel(L"Progman");
    if (!progman) {
        spdlog::error("attach failed: Progman not found");
        LogDesktopWindowTree();
        return false;
    }
    const HWND progmanHwnd = Win32WindowTree::ToHwnd(*progman);
    const bool hasWorkerW =
        tree.FindChild(*progman, L"WorkerW").has_value() || tree.FindWorkerWAfterIconHost().has_value();
    if (!hasWorkerW) {
        DWORD_PTR result = 0;
        SendMessageTimeoutW(progmanHwnd, kSpawnWorkerW, 0, 0, SMTO_NORMAL, 1000, &result);
        spdlog::info("sent 0x052C to Progman");
    }

    layout_ = DetectLayout(tree);
    bool placed = false;
    if (layout_ == DesktopLayout::Raised) {
        placed = AttachRaised(progmanHwnd);
    } else if (layout_ == DesktopLayout::Classic) {
        if (const std::optional<WindowRef> workerW = tree.FindWorkerWAfterIconHost()) {
            placed = AttachClassic(Win32WindowTree::ToHwnd(*workerW));
        }
    }

    if (!placed || !IsHealthy()) {
        spdlog::error("attach failed (layout {})", ToString(layout_));
        LogDesktopWindowTree();
        return false;
    }
    spdlog::info("attached: layout {}, parent 0x{:X}", ToString(layout_), reinterpret_cast<std::uintptr_t>(parent_));
    return true;
}

bool DesktopHost::AttachRaised(HWND progman) {
    iconView_ = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    if (iconView_ == nullptr) {
        return false;
    }
    const LONG_PTR exStyle = GetWindowLongPtrW(window_, GWL_EXSTYLE);
    SetWindowLongPtrW(window_, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
    SetLayeredWindowAttributes(window_, 0, 255, LWA_ALPHA);
    MakeChildOf(progman);
    return Place(iconView_);  
}

bool DesktopHost::AttachClassic(HWND workerW) {
    iconView_ = nullptr;
    MakeChildOf(workerW);
    return Place(HWND_TOP);
}

void DesktopHost::MakeChildOf(HWND parent) {
    const LONG_PTR style = GetWindowLongPtrW(window_, GWL_STYLE);
    SetWindowLongPtrW(window_, GWL_STYLE, (style & ~static_cast<LONG_PTR>(WS_POPUP)) | WS_CHILD);
    SetParent(window_, parent);
    parent_ = parent;
}

bool DesktopHost::Place(HWND insertAfter) {
    RECT rect = PrimaryMonitorRect();
    MapWindowPoints(nullptr, parent_, reinterpret_cast<POINT*>(&rect), 2);
    return SetWindowPos(window_, insertAfter, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                        SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED) != FALSE;
}

} 