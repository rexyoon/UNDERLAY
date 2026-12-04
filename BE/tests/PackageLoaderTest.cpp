// 배경 폴더 훑기 (library/PackageLoader) — 임시 폴더에 진짜 파일을 만들어 확인한다
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

#include "library/PackageLoader.h"

namespace {

namespace fs = std::filesystem;
using underlay::library::LoadPackages;
using underlay::library::LoadReport;

constexpr std::string_view kShaderJson = R"({"format":1,"type":"shader","title":"T","entry":"main.hlsl"})";

void WriteFile(const fs::path& path, std::string_view text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary) << text;
}

// 테스트마다 새 임시 폴더를 만들고, 끝나면 지운다
class PackageLoaderTest : public ::testing::Test {
protected:
    void SetUp() override {
        root_ = fs::temp_directory_path() /
                ("underlay-loader-" + std::string(::testing::UnitTest::GetInstance()->current_test_info()->name()));
        fs::remove_all(root_);
        fs::create_directories(root_);
    }
    void TearDown() override {
        std::error_code ignored;
        fs::remove_all(root_, ignored);
    }
    // 정상 셰이더 패키지 하나 (project.json + main.hlsl)
    void AddShader(const fs::path& folder, std::string_view title) {
        WriteFile(root_ / folder / "project.json",
                  R"({"format":1,"type":"shader","title":")" + std::string(title) + R"(","entry":"main.hlsl"})");
        WriteFile(root_ / folder / "main.hlsl", "float4 main() : SV_Target { return 1; }");
    }
    fs::path root_;
};

TEST_F(PackageLoaderTest, LoadsShaderPackagesInFolderNameOrder) {
    AddShader("b-second", "Second");
    AddShader("a-first", "First");
    AddShader("c-third", "Third");
    WriteFile(root_ / "readme.txt", "not a folder");  // 폴더가 아닌 파일은 조용히 무시

    const LoadReport report = LoadPackages(root_);
    ASSERT_EQ(report.packages.size(), 3u);
    EXPECT_EQ(report.packages[0].package.title, "First");
    EXPECT_EQ(report.packages[1].package.title, "Second");
    EXPECT_EQ(report.packages[2].package.title, "Third");
    EXPECT_EQ(report.packages[0].folder, root_ / "a-first");
    EXPECT_TRUE(report.skipped.empty());
}

TEST_F(PackageLoaderTest, SkipsBadPackagesWithReasons) {
    AddShader("a-good", "Good");
    WriteFile(root_ / "b-broken" / "project.json", "{ not json");
    WriteFile(root_ / "c-noentry" / "project.json", kShaderJson);  // main.hlsl이 없다
    WriteFile(root_ / "d-video" / "project.json", R"({"format":1,"type":"video","entry":"clip.mp4"})");
    WriteFile(root_ / "d-video" / "clip.mp4", "");
    fs::create_directories(root_ / "e-empty");

    const LoadReport report = LoadPackages(root_);
    ASSERT_EQ(report.packages.size(), 1u);
    EXPECT_EQ(report.packages[0].package.title, "Good");
    ASSERT_EQ(report.skipped.size(), 4u);  // 이름순으로 하나씩
    EXPECT_EQ(report.skipped[0], "b-broken: project.json is not a valid JSON object");
    EXPECT_EQ(report.skipped[1], "c-noentry: entry file not found: main.hlsl");
    EXPECT_EQ(report.skipped[2], "d-video: video is not supported yet");
    EXPECT_EQ(report.skipped[3], "e-empty: no project.json");
}

TEST_F(PackageLoaderTest, ReportsKoreanFolderNamesAsUtf8) {
    fs::create_directories(root_ / L"배경");
    const LoadReport report = LoadPackages(root_);
    ASSERT_EQ(report.skipped.size(), 1u);
    EXPECT_EQ(report.skipped[0], "\xEB\xB0\xB0\xEA\xB2\xBD: no project.json");  // "배경" UTF-8
}

TEST_F(PackageLoaderTest, MissingRootIsReportedNotThrown) {
    const LoadReport report = LoadPackages(root_ / "does-not-exist");
    EXPECT_TRUE(report.packages.empty());
    ASSERT_EQ(report.skipped.size(), 1u);
    EXPECT_EQ(report.skipped[0], "cannot list the wallpaper folder");
}

}  // namespace
