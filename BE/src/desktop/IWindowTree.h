#pragma once
#include <cstdint>
#include<optional>
#include<string_view>
namespace underlay::desktop {	
	struct WindowRef {
		std::uintptr_t id = 0;
            friend bool operator==(const WindowRef&, const WindowRef&) = default;
	};
        inline constexpr std::uint32_t kExStyleNoRedirectionBitmap = 0x00200000;
        class IWindowTree {
        public:
            virtual ~IWindowTree() = default;
            virtual std::optional<WindowRef> FindTopLevel(std::wstring_view className) const = 0;
            virtual std::optional<WindowRef> FindChild(WindowRef parent, std::wstring_view className) const = 0;
            virtual bool HasExStyle(WindowRef window, std::uint32_t style) const = 0;
            virtual std::optional<WindowRef> FindWorkerWAfterIconHost() const = 0;
            };
        }
