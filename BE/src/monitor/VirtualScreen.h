#pragma once
#include <string>
#include <vector>
#include "monitor/MonitorInfo.h"

namespace underlay::monitor {
	Rect VirtualBounds(const std::vector<MonitorInfo>& monitors);
	Rect ToClient(const Rect& screen, int originX, int originY);
	struct MonitorChanges {
		std::vector<std::string> added;
		std::vector<std::string> removed;
		std::vector<std::string> changed;
                bool Empty() const { return added.empty() && removed.empty() && changed.empty();}
	};
        MonitorChanges DiffMonitors(const std::vector<MonitorInfo>& before, const std::vector<MonitorInfo>& after);
        }