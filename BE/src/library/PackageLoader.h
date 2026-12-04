#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include "library/Package.h"
namespace underlay::library {
	struct LoadedPackage {
		std::filesystem::path folder;
            Package package;
	};
	struct LoadReport {
		std::vector<LoadedPackage> packages;
            std::vector<std::string> skipped;
	};
	LoadReport LoadPackages(const std::filesystem::path& root);
}