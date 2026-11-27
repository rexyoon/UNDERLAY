#include "desktop/LayoutDetector.h"
#include <optional>
namespace underlay::desktop {
	DesktopLayout DetectLayout(const IWindowTree& tree) { const std::optional<WindowRef> progman = tree.FindTopLevel(L"Progman");
	if (!progman) {
                return DesktopLayout::Unknown;
	}
        const bool iconsInProgman = tree.FindChild(*progman, L"SHELLDLL_DefView").has_value();
        if (iconsInProgman && tree.HasExStyle(*progman, kExStyleNoRedirectionBitmap)) {
            return DesktopLayout::Raised;
        }
        return tree.FindWorkerWAfterIconHost() ? DesktopLayout::Classic : DesktopLayout::Unknown;
	}
    const char* ToString(DesktopLayout layout) {
        switch (layout) { 
        case DesktopLayout::Classic:return "CLASSIC";
        case DesktopLayout::Raised:return "RAISED";
        case DesktopLayout::Unknown:return "UNKNOWN";
        }
        return "UNKNOWN";
        }
        }