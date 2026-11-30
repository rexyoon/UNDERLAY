#pragma once

#include <windows.h>

#include <memory>

#include "app/MainWindow.h"
#include "app/TrayIcon.h"
#include "core/Win32Handle.h"
#include "desktop/DesktopHost.h"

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
					std::unique_ptr<MainWindow> wallpaper_;
					std::unique_ptr<desktop::DesktopHost> host_;
        };
}
