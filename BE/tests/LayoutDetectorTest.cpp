// desktop/LayoutDetector의 구조 감지 검증 (가짜 창 트리로, 진짜 바탕화면 없이).
// 기대값 (2026-11-26 계획 승인 때 맞춤):
//   CLASSIC → Classic, RAISED → Raised, Progman 없음 → Unknown, 아이콘 호스트 뒤 WorkerW 없음 → Unknown

#include <gtest/gtest.h>

#include <string>

#include "FakeWindowTree.h"
#include "desktop/LayoutDetector.h"

using underlay::desktop::DesktopLayout;
using underlay::desktop::DetectLayout;
using underlay::desktop::kExStyleNoRedirectionBitmap;
using underlay::desktop::ToString;
using underlay::test::FakeWindowTree;

// Windows 10 ~ 11 23H2, 0x052C 뒤: 아이콘이 WorkerW로 옮겨 가고 그 다음에 배경용 WorkerW
TEST(LayoutDetector, ClassicTree) {
    FakeWindowTree tree;
    const auto iconHost = tree.Add(L"WorkerW");
    tree.Add(L"SHELLDLL_DefView", iconHost);
    const auto background = tree.Add(L"WorkerW");
    tree.Add(L"Progman");

    EXPECT_EQ(DetectLayout(tree), DesktopLayout::Classic);
    // 가짜 트리 자체가 "아이콘 호스트 다음 WorkerW"를 맞게 고르는지도 확인
    ASSERT_TRUE(tree.FindWorkerWAfterIconHost().has_value());
    EXPECT_EQ(tree.FindWorkerWAfterIconHost()->id, background);
}

// Windows 11 24H2+: Progman(리디렉션 비트맵 없음) 안에 아이콘 뷰와 WorkerW가 함께 있다
TEST(LayoutDetector, RaisedTree) {
    FakeWindowTree tree;
    const auto progman = tree.Add(L"Progman", 0, kExStyleNoRedirectionBitmap);
    tree.Add(L"SHELLDLL_DefView", progman);
    tree.Add(L"WorkerW", progman);

    EXPECT_EQ(DetectLayout(tree), DesktopLayout::Raised);
}

TEST(LayoutDetector, NoProgmanIsUnknown) {
    FakeWindowTree tree;
    const auto iconHost = tree.Add(L"WorkerW");
    tree.Add(L"SHELLDLL_DefView", iconHost);
    tree.Add(L"WorkerW");  // 배경 WorkerW가 있어도 Progman이 없으면 판단하지 않는다

    EXPECT_EQ(DetectLayout(tree), DesktopLayout::Unknown);
}

// CLASSIC PC에서 0x052C를 보내기 전 모습: 아이콘은 Progman 안, 스타일은 보통, 배경 WorkerW 없음
TEST(LayoutDetector, IconHostWithoutWorkerWIsUnknown) {
    FakeWindowTree tree;
    const auto progman = tree.Add(L"Progman");
    tree.Add(L"SHELLDLL_DefView", progman);

    EXPECT_EQ(DetectLayout(tree), DesktopLayout::Unknown);
}

TEST(LayoutDetector, ToStringNames) {
    EXPECT_EQ(std::string(ToString(DesktopLayout::Classic)), "CLASSIC");
    EXPECT_EQ(std::string(ToString(DesktopLayout::Raised)), "RAISED");
    EXPECT_EQ(std::string(ToString(DesktopLayout::Unknown)), "UNKNOWN");
}
