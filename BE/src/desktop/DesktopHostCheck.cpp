#include "desktop/DesktopHost.h"
#include<spdlog/spdlog.h>

namespace underlay::desktop {
	bool DesktopHost::IsHealthy() const {
		if (parent_ == nullptr || GetAncestor(window_, GA_PARENT) != parent_) {
                spdlog::warn("self-check: parent changed");
                    return false;
	}
		RECT actual{};
		GetWindowRect(window_, &actual);
		const RECT expected = PrimaryMonitorRect();
		if (!IsWindowVisible(window_) || !EqualRect(&actual, &expected)) {
                    spdlog::warn("self-check: hidden or moved, rect=({},{})-({},{})", actual.left, actual.top,
                                 actual.right, actual.bottom);
                    return false;
				}
		if (iconView_ != nullptr && GetWindow(iconView_, GW_HWNDNEXT) != window_) {
			spdlog::warn("self-check: Z order changed");
                    return false;
		}
                return true;
	}
	void DesktopHost::Detach() {
		if (parent_ == nullptr) {
                return;
		}
		if (IsWindow(window_)) {
                    ShowWindow(window_, SW_HIDE);
		}
		parent_ = nullptr;
        iconView_ = nullptr;
		SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, wallpaper_.data(), 0);
        spdlog::info("detached, wallpaper re-applied");
	}
}