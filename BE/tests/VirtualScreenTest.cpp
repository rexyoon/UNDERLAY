#include "monitor/VirtualScreen.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

using underlay::monitor::CursorToMonitorUv;
using underlay::monitor::DiffMonitors;
using underlay::monitor::MonitorInfo;
using underlay::monitor::Rect;
using underlay::monitor::ToClient;
using underlay::monitor::VirtualBounds;

namespace {

// 이 PC와 같은 구성: 주 모니터 + 그 왼쪽의 보조 모니터 (2560×1440 두 대)
MonitorInfo Primary() {
    return {"primary", {0, 0, 2560, 1440}, 96, true};
}
MonitorInfo Left() {
    return {"left", {-2560, 0, 0, 1440}, 96, false};
}

}  // namespace

TEST(VirtualScreen, BoundsCoverPrimaryAndLeftMonitor) {
    EXPECT_EQ(VirtualBounds({Primary(), Left()}), (Rect{-2560, 0, 2560, 1440}));
}

TEST(VirtualScreen, BoundsOfNoMonitorsIsEmpty) {
    EXPECT_EQ(VirtualBounds({}), (Rect{}));
}

TEST(VirtualScreen, ToClientShiftsNegativeCoordinatesToZero) {
    // 바탕화면 부모 창의 왼쪽 위 = 가상 화면 원점 (-2560, 0)
    EXPECT_EQ(ToClient(Left().bounds, -2560, 0), (Rect{0, 0, 2560, 1440}));
    EXPECT_EQ(ToClient(Primary().bounds, -2560, 0), (Rect{2560, 0, 5120, 1440}));
}

TEST(VirtualScreen, MonitorAboveHasNegativeTop) {
    const MonitorInfo above{"above", {0, -1080, 1920, 0}, 96, false};
    const Rect all = VirtualBounds({Primary(), above});
    EXPECT_EQ(all, (Rect{0, -1080, 2560, 1440}));
    EXPECT_EQ(ToClient(above.bounds, all.left, all.top), (Rect{0, 0, 1920, 1080}));
    EXPECT_EQ(ToClient(Primary().bounds, all.left, all.top), (Rect{0, 1080, 2560, 2520}));
}

TEST(VirtualScreen, CursorAtCenterOfPrimaryIsHalfHalf) {
    const auto uv = CursorToMonitorUv(1280, 720, Primary().bounds);
    EXPECT_FLOAT_EQ(uv.u, 0.5f);
    EXPECT_FLOAT_EQ(uv.v, 0.5f);
}

TEST(VirtualScreen, CursorOnLeftMonitorUsesItsOwnOrigin) {
    const auto uv = CursorToMonitorUv(-1280, 360, Left().bounds);
    EXPECT_FLOAT_EQ(uv.u, 0.5f);
    EXPECT_FLOAT_EQ(uv.v, 0.25f);
}

TEST(VirtualScreen, CursorOnAnotherMonitorIsNotClamped) {
    // 커서는 주 모니터 가운데, 기준은 왼쪽 모니터 → 오른쪽 바깥 1.5
    const auto uv = CursorToMonitorUv(1280, 720, Left().bounds);
    EXPECT_FLOAT_EQ(uv.u, 1.5f);
    EXPECT_FLOAT_EQ(uv.v, 0.5f);
}

TEST(VirtualScreen, CursorOnEmptyRectIsZero) {
    const auto uv = CursorToMonitorUv(100, 100, Rect{});
    EXPECT_FLOAT_EQ(uv.u, 0.0f);
    EXPECT_FLOAT_EQ(uv.v, 0.0f);
}

TEST(VirtualScreen, DiffOfSameListIsEmpty) {
    EXPECT_TRUE(DiffMonitors({Primary(), Left()}, {Primary(), Left()}).Empty());
}

TEST(VirtualScreen, DiffFindsRemovedAndAdded) {
    const MonitorInfo right{"right", {2560, 0, 4480, 1080}, 96, false};
    const auto changes = DiffMonitors({Primary(), Left()}, {Primary(), right});
    EXPECT_EQ(changes.removed, (std::vector<std::string>{"left"}));
    EXPECT_EQ(changes.added, (std::vector<std::string>{"right"}));
    EXPECT_TRUE(changes.changed.empty());
}

TEST(VirtualScreen, DiffFindsBoundsOrDpiChange) {
    MonitorInfo moved = Left();
    moved.bounds = {-1920, 0, 0, 1080};
    MonitorInfo scaled = Primary();
    scaled.dpi = 144;  // 배율 150%
    const auto changes = DiffMonitors({Primary(), Left()}, {scaled, moved});
    EXPECT_EQ(changes.changed, (std::vector<std::string>{"primary", "left"}));
    EXPECT_TRUE(changes.added.empty());
    EXPECT_TRUE(changes.removed.empty());
}
