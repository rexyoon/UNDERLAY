#pragma once
#include <windows.h>
#include <variant>
namespace underlay::render {
	struct AddTarget {
		HWND window = nullptr;
		UINT width = 0;
        UINT height = 0;
	};
	struct SetPaused {
            bool paused = false;
	};
        struct Stop {};
		using RenderCommand = std::variant<AddTarget, SetPaused, Stop>;
    }