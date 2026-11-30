#include "monitor/MonitorManager.h"
#include <windows.h>
#include <ShellScalingApi.h>
#include <spdlog/spdlog.h>
#include <utility>
#include "core/StringConvert.h"
#include "monitor/VirtualScreen.h"
namespace underlay::monitor {
	namespace {
		std::string StableId(const wchar_t* deviceName) {
			DISPLAY_DEVICEW device{};
			device.cb = sizeof(device);
                        if (EnumDisplayDevicesW(deviceName, 0, &device, EDD_GET_DEVICE_INTERFACE_NAME) &&
                            device.DeviceID[0] != L'\0') {
                            return core::WideToUtf8(device.DeviceID);
						}
                        return core::WideToUtf8(deviceName);
		}
		BOOL CALLBACK AddMonitor(HMONITOR handle, HDC, LPRECT, LPARAM state) {
                    auto* monitors = reinterpret_cast<std::vector<MonitorInfo>*>(state);
                    MONITORINFOEXW info{};
                    info.cbSize = sizeof(info);
					if (!GetMonitorInfoW(handle, &info)) {
                        return TRUE;
					}
					UINT dpiX = 96;
					UINT dpiY = 96;
					GetDpiForMonitor(handle, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
                                        const RECT& r = info.rcMonitor;
                                        monitors->push_back({StableId(info.szDevice),
                                                             {r.left, r.top, r.right, r.bottom},
                                                             dpiX,
                                                             (info.dwFlags & MONITORINFOF_PRIMARY) != 0});
                                        return TRUE;
										}

				}
                std::vector<MonitorInfo> MonitorManager::Enumerate(){
					std::vector<MonitorInfo> monitors;
                    EnumDisplayMonitors(nullptr, nullptr, &AddMonitor, reinterpret_cast<LPARAM>(&monitors));
                                        return monitors;
	}
                bool MonitorManager::Refresh() { std::vector<MonitorInfo> latest = Enumerate();
                    const bool changed = !DiffMonitors(monitors_, latest).Empty();
                monitors_ = std::move(latest);
                return changed;
                }
                void MonitorManager::LogMonitors() const {
                    const Rect all = VirtualBounds(monitors_);
                    spdlog::info("monitors: {}, virtual screen ({},{})-({},{})", monitors_.size(), all.left, all.top, all.right, all.bottom);
                    for (const MonitorInfo& monitor : monitors_) {
                        const Rect& b = monitor.bounds;
                        spdlog::info("  monitor{} ({},{})-({},{}) dpi {} id {}", monitor.primary ? " [primary]" : "",
                                     b.left, b.top, b.right, b.bottom, monitor.dpi, monitor.id);
                    }
                }
}