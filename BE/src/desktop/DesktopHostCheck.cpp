#include "desktop/DesktopHost.h"
#include<spdlog/spdlog.h>

#include <cwchar>

namespace underlay::desktop {
	// 아이콘 뷰보다 아래, 배경 WorkerW보다 위에 있는가. 모니터 창이 여러 개라 '바로 아래'가 아니라 그 사이면 된다
	bool DesktopHost::IsBelowIcons() const {
		for (HWND next = GetWindow(iconView_, GW_HWNDNEXT); next != nullptr; next = GetWindow(next, GW_HWNDNEXT)) {
			if (next == window_) {
				return true;
			}
			wchar_t className[16] = {};
			GetClassNameW(next, className, 16);
			if (std::wcscmp(className, L"WorkerW") == 0) {
				return false;  // 배경 레이어까지 내려왔는데 내 창이 없었다 = 배경 아래로 밀려났다
			}
		}
		return false;
	}

	bool DesktopHost::IsHealthy() const {
		if (parent_ == nullptr || GetAncestor(window_, GA_PARENT) != parent_) {
                spdlog::warn("self-check: parent changed");
                    return false;
	}
		RECT actual{};
		GetWindowRect(window_, &actual);
		if (!IsWindowVisible(window_) || !EqualRect(&actual, &screenRect_)) {
                    spdlog::warn("self-check: hidden or moved, rect=({},{})-({},{})", actual.left, actual.top,
                                 actual.right, actual.bottom);
                    return false;
				}
		if (iconView_ != nullptr && !IsBelowIcons()) {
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