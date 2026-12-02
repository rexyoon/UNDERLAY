#pragma once 
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "library/PropertyValue.h"

namespace underlay::library {
enum class WallpaperType {kShader, kVideo, kImage, kWeb};
	struct Package {
		int format = 0;
        WallpaperType type = WallpaperType::kShader;
		std::string title;
		std::string entry;
		std::string preview;
		bool audioReactive = false;
		std::vector<PropertyDef> properties;
	};
	struct ParseResult {
		std::optional<Package> package;
            std::vector<std::string> errors;
        };
        
	using FileExists = std::function<bool(std::string_view relativePath)>;
        ParseResult ParsePackage(std::string_view jsonText, const FileExists& fileExists);
		std::optional<Color> ParseColor(std::string_view text);
        const char* ToString(WallpaperType type);
        }