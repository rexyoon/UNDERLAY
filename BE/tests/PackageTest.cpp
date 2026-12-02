// project.json 읽기·검증 (library/Package) — 기대값은 Phase 3 계획 승인 때 맞춘 것
#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <string_view>

#include "library/Package.h"

namespace {

using underlay::library::Color;
using underlay::library::FileExists;
using underlay::library::ParseColor;
using underlay::library::ParsePackage;
using underlay::library::ParseResult;
using underlay::library::PropertyType;
using underlay::library::WallpaperType;

// spec 01-product.md 03장의 예시 그대로
constexpr std::string_view kSpecExample = R"({
  "format": 1,
  "type": "shader",
  "title": "Ring Visualizer",
  "entry": "main.hlsl",
  "preview": "preview.jpg",
  "audioReactive": true,
  "properties": {
    "ringColor": { "type": "color", "default": "#2fd9c6" },
    "sensitivity": { "type": "slider", "min": 0.2, "max": 3.0, "default": 1.0 }
  }
})";

const FileExists kAllExist = [](std::string_view) { return true; };

// 최소한의 정상 패키지에 properties 부분만 바꿔 끼운다
std::string WithProperties(const std::string& properties) {
    return R"({"format":1,"type":"shader","entry":"main.hlsl","properties":)" + properties + "}";
}

bool HasErrorContaining(const ParseResult& result, std::string_view text) {
    return std::any_of(result.errors.begin(), result.errors.end(),
                       [&](const std::string& e) { return e.find(text) != std::string::npos; });
}

TEST(PackageTest, ParsesSpecExample) {
    const ParseResult result = ParsePackage(kSpecExample, kAllExist);
    ASSERT_TRUE(result.package.has_value());
    EXPECT_TRUE(result.errors.empty());
    const auto& pkg = *result.package;
    EXPECT_EQ(pkg.format, 1);
    EXPECT_EQ(pkg.type, WallpaperType::kShader);
    EXPECT_EQ(pkg.title, "Ring Visualizer");
    EXPECT_EQ(pkg.entry, "main.hlsl");
    EXPECT_EQ(pkg.preview, "preview.jpg");
    EXPECT_TRUE(pkg.audioReactive);
    // 적힌 순서 그대로 (이름순이면 ringColor, sensitivity가 우연히 같으니 아래 KeepsDeclarationOrder도 본다)
    ASSERT_EQ(pkg.properties.size(), 2u);
    EXPECT_EQ(pkg.properties[0].key, "ringColor");
    EXPECT_EQ(pkg.properties[0].type, PropertyType::kColor);
    const Color color = std::get<Color>(pkg.properties[0].defaultValue);
    EXPECT_NEAR(color.r, 0x2f / 255.0f, 1e-6f);
    EXPECT_NEAR(color.g, 0xd9 / 255.0f, 1e-6f);
    EXPECT_NEAR(color.b, 0xc6 / 255.0f, 1e-6f);
    EXPECT_FLOAT_EQ(color.a, 1.0f);
    EXPECT_EQ(pkg.properties[1].key, "sensitivity");
    EXPECT_EQ(pkg.properties[1].type, PropertyType::kSlider);
    EXPECT_FLOAT_EQ(pkg.properties[1].min, 0.2f);
    EXPECT_FLOAT_EQ(pkg.properties[1].max, 3.0f);
    EXPECT_FLOAT_EQ(std::get<float>(pkg.properties[1].defaultValue), 1.0f);
}

TEST(PackageTest, KeepsDeclarationOrder) {
    const ParseResult result = ParsePackage(
        WithProperties(R"({"zeta":{"type":"slider"},"alpha":{"type":"slider"},"mid":{"type":"color"}})"), kAllExist);
    ASSERT_TRUE(result.package.has_value());
    ASSERT_EQ(result.package->properties.size(), 3u);
    EXPECT_EQ(result.package->properties[0].key, "zeta");
    EXPECT_EQ(result.package->properties[1].key, "alpha");
    EXPECT_EQ(result.package->properties[2].key, "mid");
}

TEST(PackageTest, ReadsOtherTypesWithoutProperties) {
    for (const std::string type : {"video", "image", "web"}) {
        const ParseResult result =
            ParsePackage(R"({"format":1,"type":")" + type + R"(","entry":"x.bin"})", kAllExist);
        ASSERT_TRUE(result.package.has_value()) << type;
        EXPECT_STREQ(underlay::library::ToString(result.package->type), type.c_str());
        EXPECT_TRUE(result.package->properties.empty());
    }
}

TEST(PackageTest, RejectsMissingOrWrongFormat) {
    EXPECT_TRUE(HasErrorContaining(ParsePackage(R"({"type":"shader","entry":"main.hlsl"})", kAllExist), "format"));
    const ParseResult wrong = ParsePackage(R"({"format":2,"type":"shader","entry":"main.hlsl"})", kAllExist);
    EXPECT_FALSE(wrong.package.has_value());
    EXPECT_TRUE(HasErrorContaining(wrong, "format"));
}

TEST(PackageTest, RejectsUnknownType) {
    const ParseResult result = ParsePackage(R"({"format":1,"type":"gif","entry":"a.gif"})", kAllExist);
    EXPECT_FALSE(result.package.has_value());
    EXPECT_TRUE(HasErrorContaining(result, "gif"));
}

TEST(PackageTest, RejectsMissingEntryFile) {
    const FileExists none = [](std::string_view) { return false; };
    EXPECT_TRUE(HasErrorContaining(ParsePackage(R"({"format":1,"type":"shader","entry":"main.hlsl"})", none),
                                   "not found"));
    EXPECT_TRUE(HasErrorContaining(ParsePackage(R"({"format":1,"type":"shader"})", kAllExist), "entry"));
}

TEST(PackageTest, RejectsEntryOutsideThePackage) {
    // 마지막은 json 안의 이스케이프라 실제 값은 \\server\x.hlsl (네트워크 경로)
    for (const char* entry : {"../main.hlsl", "a/../../b.hlsl", "C:/x.hlsl", "/x.hlsl", R"(\\\\server\\x.hlsl)"}) {
        const std::string json = R"({"format":1,"type":"shader","entry":")" + std::string(entry) + R"("})";
        const ParseResult result = ParsePackage(json, kAllExist);
        EXPECT_FALSE(result.package.has_value()) << entry;
        EXPECT_TRUE(HasErrorContaining(result, "relative path")) << entry;
    }
}

TEST(PackageTest, RejectsBadProperties) {
    EXPECT_TRUE(HasErrorContaining(ParsePackage(WithProperties(R"({"a":{"type":"knob"}})"), kAllExist), "knob"));
    EXPECT_TRUE(HasErrorContaining(
        ParsePackage(WithProperties(R"({"a":{"type":"slider","min":2,"max":1,"default":1.5}})"), kAllExist), "min"));
    EXPECT_TRUE(HasErrorContaining(
        ParsePackage(WithProperties(R"({"a":{"type":"slider","min":0,"max":1,"default":5}})"), kAllExist), "min"));
    EXPECT_TRUE(HasErrorContaining(
        ParsePackage(WithProperties(R"({"a":{"type":"color","default":"#12345"}})"), kAllExist), "#RRGGBB"));
    EXPECT_TRUE(HasErrorContaining(ParsePackage(WithProperties(R"({"1bad":{"type":"slider"}})"), kAllExist), "name"));
    EXPECT_TRUE(HasErrorContaining(ParsePackage(WithProperties(R"([1,2])"), kAllExist), "object"));
}

TEST(PackageTest, RejectsMoreThanSixteenSlots) {
    // 색 4개 = 16칸은 된다, 5개 = 20칸은 안 된다
    const std::string four = R"({"a":{"type":"color"},"b":{"type":"color"},"c":{"type":"color"},"d":{"type":"color"}})";
    EXPECT_TRUE(ParsePackage(WithProperties(four), kAllExist).package.has_value());
    const std::string five =
        R"({"a":{"type":"color"},"b":{"type":"color"},"c":{"type":"color"},"d":{"type":"color"},"e":{"type":"color"}})";
    const ParseResult result = ParsePackage(WithProperties(five), kAllExist);
    EXPECT_FALSE(result.package.has_value());
    EXPECT_TRUE(HasErrorContaining(result, "16 slots"));
}

TEST(PackageTest, BrokenJsonIsAnErrorNotAnException) {
    for (const char* text : {"", "{", "not json", "[1,2,3]", R"({"format":)"}) {
        ParseResult result;
        EXPECT_NO_THROW(result = ParsePackage(text, kAllExist)) << text;
        EXPECT_FALSE(result.package.has_value()) << text;
        EXPECT_FALSE(result.errors.empty()) << text;
    }
    // 문법은 맞는데 값의 타입이 틀린 경우도 예외 없이 오류로
    ParseResult wrongType;
    EXPECT_NO_THROW(wrongType = ParsePackage(R"({"format":"one","type":"shader","entry":"main.hlsl"})", kAllExist));
    EXPECT_FALSE(wrongType.package.has_value());
}

TEST(PackageTest, ParsesColorStrings) {
    const std::optional<Color> rgba = ParseColor("#ff000080");
    ASSERT_TRUE(rgba.has_value());
    EXPECT_FLOAT_EQ(rgba->r, 1.0f);
    EXPECT_FLOAT_EQ(rgba->g, 0.0f);
    EXPECT_NEAR(rgba->a, 128 / 255.0f, 1e-6f);
    EXPECT_TRUE(ParseColor("#ABCDEF").has_value());  // 대문자도 된다
    for (const char* bad : {"", "#", "ff0000", "#ff00", "#gg0000", "#ff0000ff00", "#+f0000"}) {
        EXPECT_FALSE(ParseColor(bad).has_value()) << bad;
    }
}

}  // namespace
