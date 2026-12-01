#include "core/Paths.h"
#include <windows.h>
#include <string_view>
#include "core/StringConvert.h"
#include "core/ThrowIfFailed.h"

namespace underlay::core {

std::filesystem::path ExecutableDir() {
    std::wstring buffer(MAX_PATH, L'\0');
    for (;;) {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0) {
            ThrowLastError("GetModuleFileNameW");
        }
        if (length < buffer.size()) {
            buffer.resize(length);
            return std::filesystem::path(buffer).parent_path();
        }
        buffer.resize(buffer.size() * 2);
    }
}
std::filesystem::path ShaderDir() { return ExecutableDir() / L"shaders"; }
std::string HideUserProfile(std::string text) {
    wchar_t profile[MAX_PATH]{};
    const DWORD length = GetEnvironmentVariableW(L"USERPROFILE", profile, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) {
        return text;  
    }
    const std::string from = WideToUtf8(std::wstring_view(profile, length));
    constexpr std::string_view kTo = "%USERPROFILE%";
    for (size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + kTo.size())) {
        text.replace(at, from.size(), kTo);
    }
    return text;
}
}  