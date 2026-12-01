#pragma once
#include <filesystem>
#include <string>

namespace underlay::core {
std::filesystem::path ExecutableDir();
std::filesystem::path ShaderDir();
std::string HideUserProfile(std::string text);
}