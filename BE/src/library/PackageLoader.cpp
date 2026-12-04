#include "library/PackageLoader.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <optional>
#include <system_error>
#include <utility>

#include "core/StringConvert.h"

namespace underlay::library {
namespace {

std::optional<std::string> ReadAll(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return std::nullopt;
    }
    // UTF-8 BOM은 nlohmann::json이 알아서 건너뛴다
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>{});
}

// "aurora: entry file not found: main.hlsl; unknown type 'gif'"
std::string Describe(const std::string& name, const std::vector<std::string>& errors) {
    std::string text = name + ":";
    for (size_t i = 0; i < errors.size(); ++i) {
        text += (i == 0 ? " " : "; ") + errors[i];
    }
    return text;
}

}  // namespace

LoadReport LoadPackages(const std::filesystem::path& root) {
    LoadReport report;
    std::vector<std::filesystem::path> folders;
    std::error_code ec;  // 예외 대신 오류 코드: 폴더가 없어도 앱이 죽지 않는다
    for (std::filesystem::directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
        if (it->is_directory(ec)) {
            folders.push_back(it->path());
        }
    }
    if (ec) {
        report.skipped.push_back("cannot list the wallpaper folder");
    }
    std::ranges::sort(folders);  // 이름순: 트레이 "다음 배경"의 순서

    for (const std::filesystem::path& folder : folders) {
        const std::string name = core::WideToUtf8(folder.filename().wstring());
        const std::optional<std::string> json = ReadAll(folder / L"project.json");
        if (!json) {
            report.skipped.push_back(name + ": no project.json");
            continue;
        }
        const FileExists exists = [&folder](std::string_view relative) {
            std::error_code ignored;
            return std::filesystem::is_regular_file(folder / core::Utf8ToWide(relative), ignored);
        };
        ParseResult parsed = ParsePackage(*json, exists);
        if (!parsed.package) {
            report.skipped.push_back(Describe(name, parsed.errors));
            continue;
        }
        if (parsed.package->type != WallpaperType::kShader) {
            report.skipped.push_back(name + ": " + ToString(parsed.package->type) + " is not supported yet");
            continue;
        }
        report.packages.push_back({folder, std::move(*parsed.package)});
    }
    return report;
}

}  // namespace underlay::library