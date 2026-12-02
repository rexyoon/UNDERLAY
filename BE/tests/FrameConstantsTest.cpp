#include "wallpaper/FrameConstants.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstring>

using underlay::wallpaper::FrameConstants;
using underlay::wallpaper::FrameInput;
using underlay::wallpaper::kPropertyFloats;
using underlay::wallpaper::MakeFrameConstants;

namespace {

// 셰이더가 보는 대로 352바이트를 float 88개로 읽는다 (HLSL의 iBands[1].y = 8 + 5번째 float)
std::array<float, 88> AsShaderSees(const FrameConstants& constants) {
    std::array<float, 88> raw{};
    static_assert(sizeof(raw) == sizeof(FrameConstants));
    std::memcpy(raw.data(), &constants, sizeof(raw));
    return raw;
}

}  // namespace

TEST(FrameConstants, SizeAndOffsetsMatchTheShaderCbuffer) {
    EXPECT_EQ(sizeof(FrameConstants), 352u);
    EXPECT_EQ(offsetof(FrameConstants, timeRes), 0u);
    EXPECT_EQ(offsetof(FrameConstants, mouse), 16u);
    EXPECT_EQ(offsetof(FrameConstants, bands), 32u);
    EXPECT_EQ(offsetof(FrameConstants, props), 288u);
    EXPECT_EQ(alignof(FrameConstants), 16u);
}

TEST(FrameConstants, FillsTimeResolutionBassAndMouse) {
    FrameInput input;
    input.seconds = 2.5f;
    input.bass = 0.75f;
    input.cursorU = 0.5f;
    input.cursorV = 0.25f;
    const FrameConstants c = MakeFrameConstants(input, 2560.0f, 1440.0f, {});
    EXPECT_FLOAT_EQ(c.timeRes.x, 2.5f);
    EXPECT_FLOAT_EQ(c.timeRes.y, 2560.0f);
    EXPECT_FLOAT_EQ(c.timeRes.z, 1440.0f);
    EXPECT_FLOAT_EQ(c.timeRes.w, 0.75f);
    EXPECT_FLOAT_EQ(c.mouse.x, 0.5f);
    EXPECT_FLOAT_EQ(c.mouse.y, 0.25f);
    EXPECT_FLOAT_EQ(c.mouse.z, 0.0f);
    EXPECT_FLOAT_EQ(c.mouse.w, 0.0f);
}

TEST(FrameConstants, BandsAndPropsLandWhereTheShaderReadsThem) {
    FrameInput input;
    input.bands[5] = 0.6f;    // 셰이더에서 iBands[1].y
    input.bands[63] = 0.9f;   // iBands[15].w
    std::array<float, kPropertyFloats> props{};
    props[0] = 0.3f;          // iProps[0].x
    props[6] = 0.8f;          // iProps[1].z
    const auto raw = AsShaderSees(MakeFrameConstants(input, 1.0f, 1.0f, props));
    EXPECT_FLOAT_EQ(raw[8 + 5], 0.6f);    // 32바이트 = float 8개 뒤부터 대역
    EXPECT_FLOAT_EQ(raw[8 + 63], 0.9f);
    EXPECT_FLOAT_EQ(raw[72 + 0], 0.3f);   // 288바이트 = float 72개 뒤부터 조절값
    EXPECT_FLOAT_EQ(raw[72 + 6], 0.8f);
    EXPECT_FLOAT_EQ(raw[72 + 15], 0.0f);
}
