#pragma once
#include<windows.h>
#include<cstdint>
#include<optional>
#include<string_view>
#include"desktop/IWindowTree.h"
namespace underlay::desktop {
class Win32WindowTree final : public IWindowTree {
	public:
		std::optional<WindowRef> FindTopLevel(std::wstring_view className) const override;
		std::optional<WindowRef> FindChild(WindowRef parent, std::wstring_view className) const override;
                bool HasExStyle(WindowRef window, std::uint32_t style) const override;
                std::optional<WindowRef> FindWorkerWAfterIconHost() const override;
                static HWND ToHwnd(WindowRef ref) { return reinterpret_cast<HWND>(ref.id);}
                static WindowRef FromHwnd(HWND hwnd) { return WindowRef{reinterpret_cast<std::uintptr_t>(hwnd)};}
	};
void LogDesktopWindowTree();
}