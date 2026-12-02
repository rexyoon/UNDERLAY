#pragma once
#include <array>
#include <string>
#include <vector>
#include "library/PropertyValue.h"
namespace underlay::library {
	constexpr int kPropertySlots = 16;
	struct PropertySlot {
		std::string key;
		int first = 0;
		int count = 1;
	};
	int SlotsNeeded(const std::vector<PropertyDef>& defs);
	std::vector<PropertySlot> LayoutProperties(const std::vector<PropertyDef>& defs);
	std::string MakePropertyDefines(const std::vector<PropertySlot>& slots);
        std::array<float, kPropertySlots> PackValues(const std::vector<PropertyDef>& defs,
                                                     const std::vector<PropertyValue>& values);

        }