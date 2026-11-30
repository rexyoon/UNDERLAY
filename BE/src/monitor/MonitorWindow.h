#pragma once
#include <windows.h>
#include "core/Win32Handle.h"
#include "monitor/MonitorInfo.h"

namespace underlay::monitor {
	class MonitorWindow {
		public: 
			MonitorWindow(HINSTANCE instance, const MonitorInfo& monitor);
                    HWND Handle() const { return window_.get() ;}
                        const MonitorInfo& Monitor() const { return monitor_; }
						private:
							MonitorInfo monitor_;
                                                    core::UniqueWindow window_;
	};
}