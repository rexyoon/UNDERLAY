#include <cctype>
#include <charconv>
#include <utility>

#include "library/Package.h"
#include "library/PackageJson.h"

namespace underlay::library {
namespace {

// 조절값 이름은 셰이더 매크로 이름이 된다 → 영문자·숫자·밑줄, 숫자로 시작하지 않기
bool IsIdentifier(const std::string& key) {
    if (key.empty() || std::isdigit(static_cast<unsigned char>(key.front()))) {
        return false;
    }
    for (const char c : key) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') {
            return false;
        }
    }
    return true;
}

// 하나를 읽는다. 문제가 있으면 errors에 적고 nullopt
std::optional<PropertyDef> ParseProperty(const std::string& key, const Json& value, std::vector<std::string>& errors) {
    const std::string where = "property '" + key + "': ";
    if (!IsIdentifier(key) || !value.is_object()) {
        errors.push_back(where + "needs a name of letters, digits or _ and an object value");
        return std::nullopt;
    }
    PropertyDef def;
    def.key = key;
    const std::string type = value.value("type", std::string());
    if (type == "slider") {
        def.type = PropertyType::kSlider;
        def.min = value.value("min", 0.0f);
        def.max = value.value("max", 1.0f);
        const float defaultValue = value.value("default", def.min);
        if (def.min > def.max || defaultValue < def.min || defaultValue > def.max) {
            errors.push_back(where + "needs min <= default <= max");
            return std::nullopt;
        }
        def.defaultValue = defaultValue;
    } else if (type == "color") {
        def.type = PropertyType::kColor;
        const std::optional<Color> color = ParseColor(value.value("default", std::string("#ffffff")));
        if (!color) {
            errors.push_back(where + "default must be #RRGGBB or #RRGGBBAA");
            return std::nullopt;
        }
        def.defaultValue = *color;
    } else {
        errors.push_back(where + "unknown type '" + type + "'");
        return std::nullopt;
    }
    return def;
}

}  // namespace

void ParseProperties(const Json& properties, std::vector<PropertyDef>& out, std::vector<std::string>& errors) {
    if (!properties.is_object()) {
        errors.push_back("properties must be an object");
        return;
    }
    for (const auto& [key, value] : properties.items()) {  // ordered_json이라 적힌 순서대로 돈다
        if (std::optional<PropertyDef> def = ParseProperty(key, value, errors)) {
            out.push_back(std::move(*def));
        }
    }
}

std::optional<Color> ParseColor(std::string_view text) {
    if ((text.size() != 7 && text.size() != 9) || text.front() != '#') {
        return std::nullopt;
    }
    float channels[4] = {0.0f, 0.0f, 0.0f, 1.0f};  // 알파를 안 적으면 1 (불투명)
    const size_t count = (text.size() - 1) / 2;    // 3 또는 4
    for (size_t i = 0; i < count; ++i) {
        const char* first = text.data() + 1 + i * 2;
        unsigned int byte = 0;
        const auto [end, error] = std::from_chars(first, first + 2, byte, 16);
        if (error != std::errc{} || end != first + 2) {
            return std::nullopt;
        }
        channels[i] = static_cast<float>(byte) / 255.0f;
    }
    return Color{channels[0], channels[1], channels[2], channels[3]};
}

}  // namespace underlay::library