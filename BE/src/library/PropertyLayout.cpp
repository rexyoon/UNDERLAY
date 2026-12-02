#include "library/PropertyLayout.h"
#include <cstddef>

namespace underlay::library {
	namespace {
int SlotCount(PropertyType type) { return type == PropertyType::kColor ? 4 : 1; }
std::string SlotExpression(int slot) {
	static constexpr char kComponents[] = "xyzw";
    return "iProps[" + std::to_string(slot / 4) + "]." + kComponents[slot % 4];
}
	}
	int SlotsNeeded(const std::vector<PropertyDef>& defs) {
		int total = 0;
		for (const PropertyDef& def : defs) {
                    total += SlotCount(def.type);
		}
                return total;
	}
	std::vector<PropertySlot> LayoutProperties(const std::vector<PropertyDef>& defs) {
            std::vector<PropertySlot> slots;
			int next = 0;
			for(const PropertyDef& def : defs){
                            slots.push_back({def.key, next, SlotCount(def.type)});
                            next += SlotCount(def.type);
			}
                        return slots;
	}
	std::string MakePropertyDefines(const std::vector<PropertySlot>& slots) {
		std::string out;
		for(const PropertySlot& slot : slots){
			std::string expression;
			if (slot.count == 1) {
                            expression = SlotExpression(slot.first);
			}
			else if (slot.first % 4 == 0) {
                            expression = "iProps[" + std::to_string(slot.first / 4) + "]";
			}
			else {
                            expression = "float4(";
							for (int i = 0; i < slot.count; ++i) {
                                expression += (i == 0 ? "" : ", ") + SlotExpression(slot.first + i);
							}
                                                        expression += ")";
			}
                        out += "#define " + slot.key + " " + expression + "\n";
		}
                return out;
	}
	std::array<float, kPropertySlots> PackValues(const std::vector<PropertyDef>& defs, const std::vector<PropertyValue>& values) {
            std::array<float, kPropertySlots> packed{};
            size_t next = 0;
			for (size_t i = 0; i < defs.size() && i < values.size(); ++i) {
				if (const float* number = std::get_if<float>(&values[i])) {
                                if (next + 1 > packed.size()) {break;}
                                packed[next++] = *number;
				} else if (const Color* color = std::get_if<Color>(&values[i])) {
                                    if (next + 4 > packed.size()) {break;}
                                    packed[next++] = color->r;
                                    packed[next++] = color->g;
                                    packed[next++] = color->b;
                                    packed[next++] = color->a;
								}
			}
                        return packed;
		}
        }
