#include "monitor/MonitorWindow.h"
#include <spdlog/spdlog.h>
#include "core/ThrowIfFailed.h"
namespace underlay::monitor {
	namespace {
constexpr wchar_t kClassName[] = L"UnderlayMonitorWindow";
void RegisterClassOnce(HINSTANCE instance) {
	WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
	wc.lpfnWndProc = DefWindowProcW;
	wc.hInstance = instance;
        wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        wc.lpszClassName = kClassName;
        if (RegisterClassExW(&wc) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            core::ThrowLastError("RegisterClassExW (monitor window)");
			}
		}
	}
	MonitorWindow::MonitorWindow(HINSTANCE instance, const MonitorInfo& monitor) : monitor_(monitor) {
		RegisterClassOnce(instance);
            window_.reset(CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassName, L"UNDERLAY monitor",
                                          WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr));
			if (!window_) {
                core::ThrowLastError("CreateWindowExW (monitor window)");
			}
                        spdlog::info("monitor window created{} ({},{})-({},{})", monitor_.primary ? " [primary]" : "",
                                     monitor_.bounds.left, monitor_.bounds.top, monitor_.bounds.right,
                                     monitor_.bounds.bottom);
	}
}