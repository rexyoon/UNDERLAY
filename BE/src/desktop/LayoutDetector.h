#pragma once
#include "desktop/IWindowTree.h"
namespace underlay::desktop {
	enum class DesktopLayout {
		Classic, Raised, Unknown
	};
	DesktopLayout DetectLayout(const IWindowTree& tree);
        const char* ToString(DesktopLayout layout);
        }