// 조절값 → iProps 16칸 배정과 이름 매크로 (library/PropertyLayout) — 기대값은 Phase 3 계획 승인 때 맞춘 것
#include <gtest/gtest.h>

#include <vector>

#include "library/PropertyLayout.h"

namespace {

using underlay::library::Color;
using underlay::library::PropertyDef;
using underlay::library::PropertyType;
using underlay::library::PropertyValue;

PropertyDef Slider(const char* key) { return {key, PropertyType::kSlider, 0.0f, 1.0f, 0.0f}; }
PropertyDef ColorDef(const char* key) { return {key, PropertyType::kColor, 0.0f, 1.0f, Color{}}; }

TEST(PropertyLayoutTest, SliderColorSliderArePackedWithoutGaps) {
    const std::vector<PropertyDef> defs = {Slider("speed"), ColorDef("tint"), Slider("glow")};
    EXPECT_EQ(underlay::library::SlotsNeeded(defs), 6);
    const auto slots = underlay::library::LayoutProperties(defs);
    ASSERT_EQ(slots.size(), 3u);
    EXPECT_EQ(slots[0].first, 0);
    EXPECT_EQ(slots[0].count, 1);
    EXPECT_EQ(slots[1].first, 1);
    EXPECT_EQ(slots[1].count, 4);
    EXPECT_EQ(slots[2].first, 5);
    EXPECT_EQ(slots[2].count, 1);
}

TEST(PropertyLayoutTest, MakesNamedMacros) {
    const std::vector<PropertyDef> defs = {Slider("speed"), ColorDef("tint"), Slider("glow"), Slider("a"),
                                           Slider("b"), ColorDef("base")};
    // 칸: speed 0, tint 1~4, glow 5, a 6, b 7, base 8~11 (float4 경계에 딱 맞음)
    const std::string defines =
        underlay::library::MakePropertyDefines(underlay::library::LayoutProperties(defs));
    EXPECT_EQ(defines,
              "#define speed iProps[0].x\n"
              "#define tint float4(iProps[0].y, iProps[0].z, iProps[0].w, iProps[1].x)\n"
              "#define glow iProps[1].y\n"
              "#define a iProps[1].z\n"
              "#define b iProps[1].w\n"
              "#define base iProps[2]\n");
}

TEST(PropertyLayoutTest, PacksValuesInSlotOrder) {
    const std::vector<PropertyDef> defs = {Slider("speed"), ColorDef("tint"), Slider("glow")};
    const std::vector<PropertyValue> values = {0.5f, Color{0.1f, 0.2f, 0.3f, 0.4f}, 2.0f};
    const auto packed = underlay::library::PackValues(defs, values);
    const std::array<float, 16> expected = {0.5f, 0.1f, 0.2f, 0.3f, 0.4f, 2.0f};  // 나머지는 0
    EXPECT_EQ(packed, expected);
}

TEST(PropertyLayoutTest, EmptyListGivesNothing) {
    EXPECT_EQ(underlay::library::SlotsNeeded({}), 0);
    EXPECT_TRUE(underlay::library::MakePropertyDefines({}).empty());
    EXPECT_EQ(underlay::library::PackValues({}, {}), (std::array<float, 16>{}));
}

}  // namespace
