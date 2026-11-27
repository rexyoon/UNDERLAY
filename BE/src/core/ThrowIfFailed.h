#pragma once

#include <windows.h>

#include <format>
#include <stdexcept>

namespace underlay::core {
inline void ThrowIfFailed(HRESULT hr, const char* what) {
    if (FAILED(hr)) {
        throw std::runtime_error(std::format("{} failed (HRESULT 0x{:08X})", what, static_cast<unsigned long>(hr)));
    }
}

[[noreturn]] inline void ThrowLastError(const char* what) {
    const DWORD error = GetLastError();
    throw std::runtime_error(std::format("{} failed (GetLastError {})", what, error));
}

} 