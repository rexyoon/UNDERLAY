#pragma once

// 테스트용 가짜 창 트리: 창 몇 개를 손으로 만들어 IWindowTree의 질문에 답한다.
// 최상위 창은 Add한 순서가 Z 순서(위 → 아래)다. Windows 헤더 없이 돈다.

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "desktop/IWindowTree.h"

namespace underlay::test {

class FakeWindowTree final : public desktop::IWindowTree {
public:
    // parent 0 = 최상위 창. 돌려주는 값이 그 창의 id다
    std::uintptr_t Add(std::wstring className, std::uintptr_t parent = 0, std::uint32_t exStyle = 0) {
        const std::uintptr_t id = windows_.size() + 1;
        windows_.push_back(Window{id, std::move(className), parent, exStyle});
        return id;
    }

    std::optional<desktop::WindowRef> FindTopLevel(std::wstring_view className) const override {
        return FindFirst(0, className);
    }

    std::optional<desktop::WindowRef> FindChild(desktop::WindowRef parent,
                                                std::wstring_view className) const override {
        return FindFirst(parent.id, className);
    }

    bool HasExStyle(desktop::WindowRef window, std::uint32_t style) const override {
        for (const Window& w : windows_) {
            if (w.id == window.id) {
                return (w.exStyle & style) == style;
            }
        }
        return false;
    }

    std::optional<desktop::WindowRef> FindWorkerWAfterIconHost() const override {
        bool iconHostSeen = false;
        for (const Window& w : windows_) {
            if (w.parent != 0) {
                continue;
            }
            if (iconHostSeen && w.className == L"WorkerW") {
                return desktop::WindowRef{w.id};
            }
            if (!iconHostSeen && FindFirst(w.id, L"SHELLDLL_DefView")) {
                iconHostSeen = true;
            }
        }
        return std::nullopt;
    }

private:
    struct Window {
        std::uintptr_t id;
        std::wstring className;
        std::uintptr_t parent;
        std::uint32_t exStyle;
    };

    std::optional<desktop::WindowRef> FindFirst(std::uintptr_t parent, std::wstring_view className) const {
        for (const Window& w : windows_) {
            if (w.parent == parent && w.className == className) {
                return desktop::WindowRef{w.id};
            }
        }
        return std::nullopt;
    }

    std::vector<Window> windows_;
};

}  // namespace underlay::test
