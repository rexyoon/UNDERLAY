#include "monitor/VirtualScreen.h"

#include <algorithm>
namespace underlay::monitor {
	namespace {
		const MonitorInfo* FindById(const std::vector<MonitorInfo>& monitors, const std::string& id) {
                                        const auto it = std::find_if(monitors.begin(), monitors.end(),
                                                                     [&id](const MonitorInfo& monitor) {
                                                                         return monitor.id == id;
                                                                     });
                return it == monitors.end() ? nullptr : &*it;
			}
        }
    Rect VirtualBounds(const std::vector<MonitorInfo>& monitors){
        if (monitors.empty()) {
            return {};
            }
        Rect bounds = monitors.front().bounds;
        for (const MonitorInfo& monitor : monitors) {
            bounds.left = std::min(bounds.left, monitor.bounds.left);
            bounds.top = std::min(bounds.top, monitor.bounds.top);
            bounds.right = std::max(bounds.right, monitor.bounds.right);
            bounds.bottom = std::max(bounds.bottom, monitor.bounds.bottom);
            }
        return bounds;
        }
            Rect ToClient(const Rect & screen, int originX, int originY) {
            return {screen.left - originX, screen.top - originY, screen.right - originX, screen.bottom - originY};
        }
        Uv CursorToMonitorUv(int x, int y, const Rect& monitor) {
            if (monitor.Width() <= 0 || monitor.Height() <= 0) {
                return {};
            }
            return {static_cast<float>(x - monitor.left) / static_cast<float>(monitor.Width()),
                    static_cast<float>(y - monitor.top) / static_cast<float>(monitor.Height())};
        }
        MonitorChanges DiffMonitors(const std::vector<MonitorInfo>& before, const std::vector<MonitorInfo>& after) {
            MonitorChanges changes;
            for (const MonitorInfo& old : before) {
                const MonitorInfo* now = FindById(after, old.id);
                if (now == nullptr) {
                    changes.removed.push_back(old.id);
                } else if (*now != old) {
                    changes.changed.push_back(old.id);
                }
            }
            for (const MonitorInfo& now : after) {
                if (FindById(before, now.id) == nullptr) {
                    changes.added.push_back(now.id);
                }
            }
            return changes;
        }
	}