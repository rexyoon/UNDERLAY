#pragma once
#include <array>
#include <cstddef>
#include "wallpaper/FrameInput.h"
namespace underlay::wallpaper {
inline constexpr int kPropertyFloats = 16;
struct Float4 {
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float w = 0.0f;
};
struct alignas(16) FrameConstants {
	Float4 timeRes;
	Float4 mouse;
	alignas(16) std::array<float, kBandCount> bands{};
    alignas(16) std::array<float, kPropertyFloats> props{};
};
static_assert(sizeof(Float4) == 16);
static_assert(sizeof(FrameConstants) == 352);
static_assert(offsetof(FrameConstants, mouse) == 16);
static_assert(offsetof(FrameConstants, bands) == 32);
static_assert(offsetof(FrameConstants, props) == 288);
inline FrameConstants MakeFrameConstants(const FrameInput& input, float width, float height, const std::array<float, kPropertyFloats>& props)
{
	FrameConstants constants;
	constants.timeRes = {input.seconds, width, height, input.bass};
        constants.mouse = {input.cursorU, input.cursorV, 0.0f, 0.0f};
		constants.bands = input.bands;
		constants.props = props;
                return constants;
}
}