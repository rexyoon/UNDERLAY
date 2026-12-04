#pragma once
#include <filesystem>
#include <string>

namespace underlay::core {
std::filesystem::path ExecutableDir();
std::filesystem::path ShaderDir();
// 배경 패키지 폴더: Debug는 FE/wallpapers 원본(있으면), 아니면 exe 옆 wallpapers 폴더 (ADR 006)
std::filesystem::path WallpaperDir();
std::string HideUserProfile(std::string text);
}