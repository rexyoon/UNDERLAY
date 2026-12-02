#include "library/Package.h"
#include <utility>
#include "library/PackageJson.h"
#include "library/PropertyLayout.h"
namespace underlay::library {
namespace {
constexpr int kFormatVersion = 1;
std::optional<WallpaperType> ParseType(const std::string& text) {
    if (text == "shader") {
        return WallpaperType::kShader;
    }
    if (text == "video") {
        return WallpaperType::kVideo;
    }
    if (text == "image") {
        return WallpaperType::kImage;
    }
    if (text == "web") {
        return WallpaperType::kWeb;
    }
    return std::nullopt;
}
bool IsSafeRelativePath(std::string_view path) {
    if (path.empty() || path.front() == '/' || path.front() == '\\') {
        return false;
    }
    return path.find(':') == std::string_view::npos && path.find("..") == std::string_view::npos;
}

} 
ParseResult ParsePackage(std::string_view jsonText, const FileExists& fileExists) {
    ParseResult result;
    std::vector<std::string>& errors = result.errors;
    const Json root = Json::parse(jsonText, nullptr, false);
    if (root.is_discarded() || !root.is_object()) {
        errors.push_back("project.json is not a valid JSON object");
        return result;
    }
    try {
        Package package;
        package.format = root.value("format", 0);
        if (package.format != kFormatVersion) {
            errors.push_back("format must be 1 (got " + std::to_string(package.format) + ")");
        }
        const std::string typeText = root.value("type", std::string());
        if (const std::optional<WallpaperType> type = ParseType(typeText)) {
            package.type = *type;
        } else {
            errors.push_back("unknown type '" + typeText + "'");
        }
        package.title = root.value("title", std::string());
        package.entry = root.value("entry", std::string());
        if (!IsSafeRelativePath(package.entry)) {
            errors.push_back("entry must be a relative path inside the package");
        } else if (!fileExists(package.entry)) {
            errors.push_back("entry file not found: " + package.entry);
        }
        package.preview = root.value("preview", std::string());
        package.audioReactive = root.value("audioReactive", false);
        if (const auto it = root.find("properties"); it != root.end()) {
            ParseProperties(*it, package.properties, errors);
        }
        if (SlotsNeeded(package.properties) > kPropertySlots) {
            errors.push_back("properties need more than 16 slots (slider 1, color 4)");
        }
        if (errors.empty()) {
            result.package = std::move(package);
        }
    } catch (const Json::exception& e) {
        errors.push_back(std::string("wrong value type: ") + e.what());
    }
    return result;
}
const char* ToString(WallpaperType type) {
    switch (type) {
        case WallpaperType::kVideo:
            return "video";
        case WallpaperType::kImage:
            return "image";
        case WallpaperType::kWeb:
            return "web";
        default:
            return "shader";
    }
}
}