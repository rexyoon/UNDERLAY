#pragma once

#include <windows.h>

#include <memory>
#include <optional>
#include <vector>

#include "app/TrayIcon.h"
#include "core/FileWatcher.h"
#include "core/Win32Handle.h"
#include "desktop/DesktopHost.h"
#include "library/PackageLoader.h"
#include "monitor/MonitorManager.h"
#include "monitor/MonitorWindow.h"
#include "render/RenderThread.h"

namespace underlay::app {
	class App {
		public:
			App(HINSTANCE instance, render::Pacing pacing);
			~App();
			App(const App&) = delete;
                        App& operator=(const App&) = delete;
            int Run();
		private:
            static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
                    LRESULT HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
					bool Reattach();
					bool AllHealthy() const;
					void StartRenderer();  // 붙은 창들로 렌더 스레드를 새로 시작한다
					bool ReattachIfMonitorsChanged();  // 모니터 목록이 정말 바뀌었을 때만 다시 붙이고 true
					void LoadWallpapers();  // 배경 폴더를 훑어 packages_를 채운다
					std::optional<render::LoadWallpaper> CurrentWallpaper() const;  // 패키지가 없으면 비어 있다
					void ShowNextWallpaper();  // 트레이 "다음 배경"
					void WatchCurrentWallpaper();  // 지금 패키지 폴더를 감시한다 (핫 리로드)

					// 모니터 하나에 붙은 창. host가 window보다 뒤에 선언 = 먼저 사라진다 (창이 살아 있을 때 복구)
					struct AttachedMonitor {
						std::unique_ptr<monitor::MonitorWindow> window;
						std::unique_ptr<desktop::DesktopHost> host;
					};

                    static constexpr wchar_t kControlClass[] = L"UnderlayControlWindow";
					static constexpr UINT kTrayMessage = WM_APP + 1;
					static constexpr UINT_PTR kHealthTimer = 1;
					static constexpr UINT kHealthIntervalMs = 5000;
					static constexpr UINT_PTR kDisplayTimer = 2;
					static constexpr UINT kDisplaySettleMs = 1000;  // 마지막 알림 뒤 이만큼 조용하면 확인한다
					static constexpr UINT kFileChangedMessage = WM_APP + 2;  // FileWatcher가 보낸다
					static constexpr UINT_PTR kReloadTimer = 3;
					static constexpr UINT kReloadDebounceMs = 200;  // 저장 한 번에 오는 알림 여러 개를 하나로

					HINSTANCE instance_ = nullptr;
					UINT taskbarCreated_ = 0;
					UINT activate_ = 0;
					core::UniqueWindow control_;
					core::UniqueIcon icon_;
					std::unique_ptr<TrayIcon> tray_;
					monitor::MonitorManager monitors_;
					std::vector<AttachedMonitor> attached_;  // 모니터마다 하나
					std::unique_ptr<render::RenderThread> renderer_;  // 창들을 빌려 그린다: 창보다 먼저 멈춰야 한다
					bool paused_ = false;  // 트레이 "일시정지" 상태
					std::vector<library::LoadedPackage> packages_;  // 이름순
					size_t current_ = 0;  // 지금 보여 주는 packages_ 번호
					std::unique_ptr<core::FileWatcher> watcher_;  // 지금 패키지 폴더 감시 (없으면 핫 리로드 꺼짐)
					render::Pacing pacing_ = render::Pacing::kTimer;  // 실행 인자 --pacing=
        };
}
