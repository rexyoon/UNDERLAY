#pragma once
#include <string>
#include <variant>

namespace underlay::library {
	struct Color {
		float r = 0.0f;
		float g = 0.0f;
		float b = 0.0f;
		float a = 1.0f;
		bool operator == (const Color&) const = default;
	};
	using PropertyValue = std::variant<float, Color>;
        enum class PropertyType {kSlider, kColor};
		struct PropertyDef {
			std::string key;
			PropertyType type = PropertyType::kSlider;
			float min = 0.0f;
			float max = 1.0f;
                        PropertyValue defaultValue = 0.0f;
		};
        }