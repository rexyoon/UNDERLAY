#pragma once

#include <windows.h>

#include <memory>
#include <vector>

#include "app/TrayIcon.h"
#include "core/Win32Handle.h"
#include "desktop/DesktopHost.h"
#include "monitor/MonitorManager.h"
#include "monitor/MonitorWindow.h"

namespace underlay::app {
	class App {
		public:
			explicit App(HINSTANCE instance);
			~App();
			App(const App&) = delete;
                        App& operator=(const App&) = delete;
            int Run();
		private:
            static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
                    LRESULT HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
					bool Reattach();
					bool AllHealthy() const;

					// 모니터 하나에 붙은 창. host가 window보다 뒤에 선언 = 먼저 사라진다 (창이 살아 있을 때 복구)
					struct AttachedMonitor {
						std::unique_ptr<monitor::MonitorWindow> window;
						std::unique_ptr<desktop::DesktopHost> host;
					};

                    static constexpr wchar_t kControlClass[] = L"UnderlayControlWindow";
					static constexpr UINT kTrayMessage = WM_APP + 1;
					static constexpr UINT_PTR kHealthTimer = 1;
					static constexpr UINT kHealthIntervalMs = 5000;

					HINSTANCE instance_ = nullptr;
					UINT taskbarCreated_ = 0;
					UINT activate_ = 0;
					core::UniqueWindow control_;
					core::UniqueIcon icon_;
					std::unique_ptr<TrayIcon> tray_;
					monitor::MonitorManager monitors_;
					std::vector<AttachedMonitor> attached_;  // 모니터마다 하나
        };
}
