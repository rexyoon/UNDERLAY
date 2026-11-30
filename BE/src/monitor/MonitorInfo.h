#pragma once

#include <string>
namespace underlay::monitor {
	struct Rect {
		int left = 0;
		int top = 0;
		int right = 0;
		int bottom = 0;
                int Width() const { return right - left; }
                int Height() const { return bottom - top; }
                bool operator==(const Rect&) const = default;
	};
	struct MonitorInfo {
		std::string id;
		Rect bounds;
		unsigned dpi = 96;
		bool primary = false;
                bool operator==(const MonitorInfo&) const = default;
	};
}