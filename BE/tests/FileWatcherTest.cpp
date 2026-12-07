// 폴더 감시 (core/FileWatcher) — 임시 폴더에 진짜 파일을 써서 메시지가 오는지 본다
#include <gtest/gtest.h>

#include <windows.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "core/FileWatcher.h"

namespace {

namespace fs = std::filesystem;
using underlay::core::FileWatcher;

constexpr UINT kChanged = WM_APP + 7;

// 메시지만 받는 숨은 창 (HWND_MESSAGE) — 화면에 안 보이고 테스트 스레드의 큐로 메시지가 온다
class FileWatcherTest : public ::testing::Test {
protected:
    void SetUp() override {
        folder_ = fs::temp_directory_path() /
                  ("underlay-watch-" + std::string(::testing::UnitTest::GetInstance()->current_test_info()->name()));
        fs::remove_all(folder_);
        fs::create_directories(folder_);
        window_ = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, nullptr, nullptr);
        ASSERT_NE(window_, nullptr);
    }
    void TearDown() override {
        DestroyWindow(window_);
        std::error_code ignored;
        fs::remove_all(folder_, ignored);
    }
    // timeout 동안 메시지를 꺼내 보며 kChanged를 센다
    int CountChanged(std::chrono::milliseconds timeout) {
        int count = 0;
        const auto until = std::chrono::steady_clock::now() + timeout;
        while (std::chrono::steady_clock::now() < until) {
            MSG msg{};
            while (PeekMessageW(&msg, window_, kChanged, kChanged, PM_REMOVE)) {
                ++count;
            }
            Sleep(10);
        }
        return count;
    }
    fs::path folder_;
    HWND window_ = nullptr;
};

TEST_F(FileWatcherTest, WritingAFilePostsTheMessage) {
    FileWatcher watcher(folder_, window_, kChanged);
    // 감시 스레드가 ReadDirectoryChangesW를 걸기 전의 변경은 놓친다 → 걸 시간을 잠깐 준다 (생성 직후 저장은 앱에선 없음)
    Sleep(100);
    std::ofstream(folder_ / "main.hlsl") << "float4 main() : SV_Target { return 1; }";
    EXPECT_GE(CountChanged(std::chrono::milliseconds(1000)), 1);
}

TEST_F(FileWatcherTest, QuietFolderPostsNothing) {
    FileWatcher watcher(folder_, window_, kChanged);
    EXPECT_EQ(CountChanged(std::chrono::milliseconds(300)), 0);
}

TEST_F(FileWatcherTest, DestructorStopsQuickly) {
    const auto start = std::chrono::steady_clock::now();
    { FileWatcher watcher(folder_, window_, kChanged); }  // 바로 끝나는 범위: 소멸자가 스레드를 멈추고 기다린다
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::milliseconds(500));
}

TEST_F(FileWatcherTest, MissingFolderThrows) {
    EXPECT_THROW(FileWatcher(folder_ / "does-not-exist", window_, kChanged), std::runtime_error);
}

}  // namespace
