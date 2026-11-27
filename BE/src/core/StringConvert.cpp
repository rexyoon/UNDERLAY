#include "core/StringConvert.h"

#include <windows.h>

#include <cstddef>
#include <limits>
#include <stdexcept>

#include "core/ThrowIfFailed.h"

namespace underlay::core {

std::wstring Utf8ToWide(std::string_view utf8) {
    if (utf8.empty()) {
        return {};
    }
    if (utf8.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("Utf8ToWide: input too long");
    }
    const int inputLength = static_cast<int>(utf8.size());

    // 1차: 버퍼 없이 필요한 길이만 묻는다. 플래그 0 = 잘못된 바이트는 U+FFFD로
    const int length = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), inputLength, nullptr, 0);
    if (length == 0) {
        ThrowLastError("MultiByteToWideChar");
    }

    // 2차: 그 길이만큼 만든 문자열에 실제로 쓴다
    std::wstring result(static_cast<std::size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), inputLength, result.data(), length);
    return result;
}

std::string WideToUtf8(std::wstring_view wide) {
    if (wide.empty()) {
        return {};
    }
    if (wide.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("WideToUtf8: input too long");
    }
    const int inputLength = static_cast<int>(wide.size());

    // CP_UTF8일 때 마지막 두 인자(기본 문자)는 반드시 nullptr
    const int length = WideCharToMultiByte(CP_UTF8, 0, wide.data(), inputLength, nullptr, 0, nullptr, nullptr);
    if (length == 0) {
        ThrowLastError("WideCharToMultiByte");
    }

    std::string result(static_cast<std::size_t>(length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), inputLength, result.data(), length, nullptr, nullptr);
    return result;
}

}  // namespace underlay::core