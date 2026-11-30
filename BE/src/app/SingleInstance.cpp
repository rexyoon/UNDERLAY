#include "app/SingleInstance.h"
#include <spdlog/spdlog.h>

namespace underlay::app {
namespace {
constexpr wchar_t kMutexName[] = L"Local\\UNDERLAY-7d3f9a2e-5b1c-4e8a-9f60-2c4b8d1e3a57";
constexpr wchar_t kActivateName[] = L"UNDERLAY-SecondInstance";

} 

SingleInstance::SingleInstance() {
    const HANDLE handle = CreateMutexW(nullptr, FALSE, kMutexName);
    const DWORD error = GetLastError();
    mutex_.reset(handle);
    if (!mutex_) {
        spdlog::warn("CreateMutexW failed (error {}), running without single-instance check", error);
        isFirst_ = true;
        return;
    }
    isFirst_ = (error != ERROR_ALREADY_EXISTS);
}

void SingleInstance::NotifyExisting() const {
    PostMessageW(HWND_BROADCAST, ActivateMessage(), 0, 0);
}

UINT SingleInstance::ActivateMessage() {
    static const UINT message = RegisterWindowMessageW(kActivateName);
    return message;
}

}