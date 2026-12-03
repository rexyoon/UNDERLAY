#pragma once
#include <windows.h>
#include <filesystem>
#include <variant>
#include "library/Package.h"
#include "monitor/MonitorInfo.h"
namespace underlay::render {
	// 프레임 박자 방식 (Phase 2 측정용, 실행 인자 --pacing=timer|vsync|primary)
	enum class Pacing {
		kTimer,    // 모두 Present(0) + 60fps 타이머로 잠든다
		kVsync,    // 모든 모니터 Present(1): 모니터마다 수직 동기를 기다린다
		kPrimary,  // 주 모니터만 Present(1), 나머지는 Present(0)
	};
	inline const char* ToString(Pacing pacing) {
		switch (pacing) {
			case Pacing::kVsync: return "vsync";
			case Pacing::kPrimary: return "primary";
			default: return "timer";
		}
	}
	struct AddTarget {
		HWND window = nullptr;
		monitor::Rect bounds;  // 모니터의 화면 좌표 (그릴 크기 + 커서 위치 계산)
		bool primary = false;  // 주 모니터인가 (Pacing::kPrimary가 쓴다)
	};
	struct SetPaused {
            bool paused = false;
	};
	// 모든 모니터의 배경을 이 패키지로 바꾼다 (컴파일이 실패하면 이전 배경 유지)
	struct LoadWallpaper {
		std::filesystem::path folder;  // 패키지 폴더 (entry는 이 폴더 기준)
		library::Package package;
	};
	struct ReloadWallpaper {};  // 지금 패키지를 다시 컴파일 (핫 리로드)
        struct Stop {};
		using RenderCommand = std::variant<AddTarget, SetPaused, LoadWallpaper, ReloadWallpaper, Stop>;
    }