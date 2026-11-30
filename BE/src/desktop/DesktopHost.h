#pragma once
#include<windows.h>
#include<string>
#include"desktop/LayoutDetector.h"
namespace underlay::desktop {
	class DesktopHost {
		public:
            DesktopHost(HWND window, const RECT& screenRect);  // screenRect: 덮을 모니터의 화면 좌표
			~DesktopHost();
			DesktopHost(const DesktopHost&) = delete;
			DesktopHost& operator=(const DesktopHost&) = delete;
			bool Attach();
			bool IsHealthy() const;
			void Detach();
                        DesktopLayout Layout() const { return layout_; }
		private:
			bool IsBelowIcons() const;
			bool AttachRaised(HWND progman);
			bool AttachClassic(HWND workerW);
            void MakeChildOf(HWND parent);
            bool Place(HWND insertAfter);

			HWND window_ = nullptr;
			RECT screenRect_{};
			HWND parent_ = nullptr;
			HWND iconView_ = nullptr;
			DesktopLayout layout_ = DesktopLayout::Unknown;
            std::wstring wallpaper_;

	};
}