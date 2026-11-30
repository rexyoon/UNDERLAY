#pragma once
#include <vector>
#include "monitor/MonitorInfo.h"
namespace underlay::monitor {
	class MonitorManager {
		public: 
			bool Refresh();
			const std::vector<MonitorInfo>& Monitors() const{return monitors_;}
                        void LogMonitors() const;

                    private:
						static std::vector<MonitorInfo> Enumerate();
                        std::vector<MonitorInfo> monitors_;
	};
}