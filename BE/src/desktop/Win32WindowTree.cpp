#include "desktop/Win32WindowTree.h"

#include <spdlog/spdlog.h>

#include <iterator>
#include <string>

#include "core/StringConvert.h"

namespace underlay::desktop {
namespace {

std::wstring ClassNameOf(HWND hwnd) {
    wchar_t buffer[256] = {};
    const int length = GetClassNameW(hwnd, buffer, static_cast<int>(std::size(buffer)));
    return std::wstring(buffer, length > 0 ? static_cast<std::size_t>(length) : 0);
}

// 창 한 줄을 남기고, 자식들을 maxDepth 단계까지 들여 써서 남긴다
void LogWindowRecursive(HWND hwnd, int depth, int maxDepth) {
    RECT rect{};
    GetWindowRect(hwnd, &rect);
    const auto style = static_cast<unsigned long>(GetWindowLongPtrW(hwnd, GWL_STYLE));
    const auto exStyle = static_cast<unsigned long>(GetWindowLongPtrW(hwnd, GWL_EXSTYLE));
    spdlog::debug("{}{} hwnd=0x{:X} style=0x{:08X} ex=0x{:08X} rect=({},{})-({},{}) visible={}",
                  std::string(static_cast<std::size_t>(depth) * 2, ' '), core::WideToUtf8(ClassNameOf(hwnd)),
                  reinterpret_cast<std::uintptr_t>(hwnd), style, exStyle, rect.left, rect.top, rect.right, rect.bottom,
                  IsWindowVisible(hwnd) != FALSE);
    if (depth >= maxDepth) {
        return;
    }
    for (HWND child = GetWindow(hwnd, GW_CHILD); child != nullptr; child = GetWindow(child, GW_HWNDNEXT)) {
        LogWindowRecursive(child, depth + 1, maxDepth);
    }
}

}  // namespace

std::optional<WindowRef> Win32WindowTree::FindTopLevel(std::wstring_view className) const {
    const std::wstring name(className);  // Win32는 NUL로 끝나는 문자열을 원한다
    HWND hwnd = FindWindowExW(nullptr, nullptr, name.c_str(), nullptr);
    if (hwnd == nullptr) {
        return std::nullopt;
    }
    return FromHwnd(hwnd);
}

std::optional<WindowRef> Win32WindowTree::FindChild(WindowRef parent, std::wstring_view className) const {
    const std::wstring name(className);
    HWND hwnd = FindWindowExW(ToHwnd(parent), nullptr, name.c_str(), nullptr);
    if (hwnd == nullptr) {
        return std::nullopt;
    }
    return FromHwnd(hwnd);
}

bool Win32WindowTree::HasExStyle(WindowRef window, std::uint32_t style) const {
    const auto exStyle = static_cast<std::uint32_t>(GetWindowLongPtrW(ToHwnd(window), GWL_EXSTYLE));
    return (exStyle & style) == style;
}

std::optional<WindowRef> Win32WindowTree::FindWorkerWAfterIconHost() const {
    HWND iconHost = nullptr;
    // 캡처 없는 람다 → 함수 포인터(WNDENUMPROC). 결과는 lParam에 실어 보낸 iconHost의 주소에 쓴다
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
                *reinterpret_cast<HWND*>(lParam) = hwnd;
                return FALSE;  // 찾았으니 그만 돈다
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&iconHost));
    if (iconHost == nullptr) {
        return std::nullopt;
    }

    // 두 번째 인자 iconHost: "이 창 다음부터" 최상위 창을 찾는다 (Z 순서)
    HWND workerW = FindWindowExW(nullptr, iconHost, L"WorkerW", nullptr);
    if (workerW == nullptr) {
        return std::nullopt;
    }
    return FromHwnd(workerW);
}

void LogDesktopWindowTree() {
    spdlog::debug("desktop window tree (top-level Progman / WorkerW, Z order top to bottom):");
    EnumWindows(
        [](HWND hwnd, LPARAM) -> BOOL {
            const std::wstring className = ClassNameOf(hwnd);
            if (className == L"Progman" || className == L"WorkerW") {
                LogWindowRecursive(hwnd, 0, 2);
            }
            return TRUE;
        },
        0);
}

}  // namespace underlay::desktop