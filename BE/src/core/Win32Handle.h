#pragma once
#include <windows.h>
#include <memory>
#include<type_traits>

namespace underlay::core {
	struct WindowDeleter {
    void operator()(HWND hwnd) const noexcept { DestroyWindow(hwnd);}
	};
	struct HandleDeleter {
		void operator()(HANDLE handle) const noexcept {
			if (handle != INVALID_HANDLE_VALUE) {
                        CloseHandle(handle);
			}
		}
	};
	struct IconDeleter {
            void operator()(HICON icon) const noexcept { DestroyIcon(icon);}
	};
	using UniqueWindow = std::unique_ptr<std::remove_pointer_t<HWND>, WindowDeleter>;
	using UniqueHandle = std::unique_ptr<std::remove_pointer_t<HANDLE>, HandleDeleter>;
	using UniqueIcon = std::unique_ptr<std::remove_pointer_t<HICON>, IconDeleter>;
}