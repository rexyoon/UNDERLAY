#pragma once
#include <windows.h>
#include <variant>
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
		UINT width = 0;
        UINT height = 0;
		bool primary = false;  // 주 모니터인가 (Pacing::kPrimary가 쓴다)
	};
	struct SetPaused {
            bool paused = false;
	};
        struct Stop {};
		using RenderCommand = std::variant<AddTarget, SetPaused, Stop>;
    }