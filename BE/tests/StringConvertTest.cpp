// core/StringConvert의 UTF-8 ↔ UTF-16 변환 검증.
// 결정 (2026-11-26): 잘못된 입력은 예외 없이 U+FFFD(대체 문자)로 바뀐다.
// 이 파일은 /utf-8로 컴파일되므로 "한글"은 UTF-8 바이트, L"한글"은 UTF-16이다.

#include <gtest/gtest.h>

#include <string>

#include "core/StringConvert.h"

using underlay::core::Utf8ToWide;
using underlay::core::WideToUtf8;

TEST(StringConvert, EmptyStaysEmpty) {
    EXPECT_EQ(Utf8ToWide(""), L"");
    EXPECT_EQ(WideToUtf8(L""), "");
}

TEST(StringConvert, AsciiBothWays) {
    EXPECT_EQ(Utf8ToWide("UNDERLAY"), L"UNDERLAY");
    EXPECT_EQ(WideToUtf8(L"UNDERLAY"), "UNDERLAY");
}

TEST(StringConvert, KoreanBothWays) {
    const std::string utf8 = "바탕화면";
    const std::wstring wide = L"바탕화면";
    EXPECT_EQ(utf8.size(), 12u);  // 한글 한 글자 = UTF-8 3바이트
    EXPECT_EQ(wide.size(), 4u);   // 한글 한 글자 = UTF-16 1단위
    EXPECT_EQ(Utf8ToWide(utf8), wide);
    EXPECT_EQ(WideToUtf8(wide), utf8);
}

TEST(StringConvert, EmojiUsesSurrogatePair) {
    const std::string utf8 = "\xF0\x9F\x8E\xB5";  // U+1F3B5 (음표)
    const std::wstring wide = Utf8ToWide(utf8);
    ASSERT_EQ(wide.size(), 2u);  // BMP 밖 문자는 UTF-16 두 단위(서로게이트 쌍)
    EXPECT_EQ(wide[0], static_cast<wchar_t>(0xD83C));
    EXPECT_EQ(wide[1], static_cast<wchar_t>(0xDFB5));
    EXPECT_EQ(WideToUtf8(wide), utf8);
}

TEST(StringConvert, InvalidUtf8BecomesReplacementChar) {
    EXPECT_EQ(Utf8ToWide("\xFF"), L"\xFFFD");
    EXPECT_EQ(Utf8ToWide("a\xC3"), L"a\xFFFD");  // 2바이트 문자가 중간에 끊김
}

TEST(StringConvert, UnpairedSurrogateBecomesReplacementChar) {
    const std::wstring lone{L'a', static_cast<wchar_t>(0xD800), L'b'};
    EXPECT_EQ(WideToUtf8(lone), "a\xEF\xBF\xBD" "b");  // U+FFFD = EF BF BD
}

TEST(StringConvert, UsesLengthNotNulTerminator) {
    // string_view는 중간에 NUL이 있어도 길이만큼 변환해야 한다
    const std::string withNul("a\0b", 3);
    const std::wstring wide = Utf8ToWide(withNul);
    ASSERT_EQ(wide.size(), 3u);
    EXPECT_EQ(wide[1], L'\0');

    // 더 긴 문자열의 일부만 가리키는 view
    const std::string full = "UNDERLAY";
    EXPECT_EQ(Utf8ToWide(std::string_view(full).substr(0, 5)), L"UNDER");
}
