#pragma once
#include <array>
namespace underlay::wallpaper {
	inline constexpr int kBandCount = 64;
	struct FrameInput {
            float seconds = 0.0f;
			float deltaSeconds = 0.0f;
			float cursorU = 0.0f;
			float cursorV = 0.0f;
			float bass = 0.0f;
			std::array<float, kBandCount> bands{};
	};
}