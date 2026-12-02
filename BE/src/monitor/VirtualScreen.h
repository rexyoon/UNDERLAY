#pragma once
#include <string>
#include <vector>
#include "monitor/MonitorInfo.h"

namespace underlay::monitor {
	Rect VirtualBounds(const std::vector<MonitorInfo>& monitors);
	Rect ToClient(const Rect& screen, int originX, int originY);
	// 화면 좌표의 커서를 모니터 기준 0~1로. 다른 모니터에 있으면 자르지 않는다 (예: 1.5)
	struct Uv {
		float u = 0.0f;
		float v = 0.0f;
	};
	Uv CursorToMonitorUv(int x, int y, const Rect& monitor);
	struct MonitorChanges {
		std::vector<std::string> added;
		std::vector<std::string> removed;
		std::vector<std::string> changed;
                bool Empty() const { return added.empty() && removed.empty() && changed.empty();}
	};
        MonitorChanges DiffMonitors(const std::vector<MonitorInfo>& before, const std::vector<MonitorInfo>& after);
        }