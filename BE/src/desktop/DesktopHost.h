#pragma once
#include<windows.h>
#include<string>
#include"desktop/LayoutDetector.h"
namespace underlay::desktop {
	class DesktopHost {
		public:
            explicit DesktopHost(HWND window);
			~DesktopHost();
			DesktopHost(const DesktopHost&) = delete;
			DesktopHost& operator=(const DesktopHost&) = delete;
			bool Attach();
			bool IsHealthy() const;
			void Detach();
                        DesktopLayout Layout() const { return layout_; }
		private:
			static RECT PrimaryMonitorRect();
			bool AttachRaised(HWND progman);
			bool AttachClassic(HWND workerW);
            void MakeChildOf(HWND parent);
            bool Place(HWND insertAfter);

			HWND window_ = nullptr;
			HWND parent_ = nullptr;
			HWND iconView_ = nullptr;
			DesktopLayout layout_ = DesktopLayout::Unknown;
            std::wstring wallpaper_;

	};
}