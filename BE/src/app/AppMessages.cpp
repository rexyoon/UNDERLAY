#include "app/App.h"

#include <spdlog/spdlog.h>

#include <exception>

#include "resource.h"

namespace underlay::app {

LRESULT CALLBACK App::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        const auto* create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
    }
    auto* self = reinterpret_cast<App*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (self == nullptr) {
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    try {
        return self->HandleMessage(hwnd, message, wParam, lParam);
    } catch (const std::exception& e) {
        spdlog::error("control message 0x{:X} failed: {}", message, e.what());
        return 0;
    }
}
LRESULT App::HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == taskbarCreated_) {
        spdlog::info("TaskbarCreated: re-adding tray icon and reattaching");
        tray_->Add();
        Reattach();
        return 0;
    }
    if (message == activate_) {
        spdlog::info("second instance was started");
        tray_->ShowBalloon(L"UNDERLAY", L"이미 실행 중이에요. 끌 때는 트레이 아이콘을 오른쪽 클릭하세요.");
        return 0;
    }
    switch (message) {
        case kTrayMessage:
            // 탐색기가 보내는 이벤트를 디버그 로그로 남긴다 (마우스 이동은 너무 많아서 뺀다)
            if (LOWORD(lParam) != WM_MOUSEMOVE) {
                spdlog::debug("tray callback: event 0x{:X}", LOWORD(lParam));
            }
            if (LOWORD(lParam) == WM_CONTEXTMENU || LOWORD(lParam) == NIN_SELECT) {
                tray_->ShowMenu(instance_, paused_);
            }
            return 0;
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_TRAY_EXIT) {
                spdlog::info("exit chosen from tray menu");
                PostQuitMessage(0);
            } else if (LOWORD(wParam) == ID_TRAY_PAUSE && renderer_) {
                paused_ = !paused_;
                spdlog::info("{} chosen from tray menu", paused_ ? "pause" : "resume");
                renderer_->Push(render::SetPaused{paused_});  // 렌더 스레드에는 명령으로만 알린다
            } else if (LOWORD(wParam) == ID_TRAY_NEXT) {
                ShowNextWallpaper();
            }
            return 0;
        case kFileChangedMessage:
            // 저장 한 번에 알림이 여러 번 온다(쓰기·크기·이름 바꾸기) → 마지막 알림 200ms 뒤에 한 번만 다시 컴파일
            SetTimer(hwnd, kReloadTimer, kReloadDebounceMs, nullptr);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
        case WM_SETTINGCHANGE:
            // 모니터 꽂기·빼기, 해상도·배율 변경 알림은 몇 초에 걸쳐 여러 번 온다
            // → 같은 ID로 SetTimer를 다시 부르면 타이머가 처음부터 다시 센다 = 마지막 알림 1초 뒤에 한 번만 확인
            spdlog::debug("display message 0x{:X}, waiting for it to settle", message);
            SetTimer(hwnd, kDisplayTimer, kDisplaySettleMs, nullptr);
            return 0;
        case WM_TIMER:
            if (wParam == kHealthTimer) {
                // 배율만 바꾸면 숨은 제어 창에는 아무 알림도 오지 않는다(2026-12-01 실측) → 5초마다 모니터 목록도 비교
                if (!ReattachIfMonitorsChanged() && !AllHealthy()) {
                    spdlog::warn("self-check failed, reattaching");
                    Reattach();
                }
            } else if (wParam == kDisplayTimer) {
                KillTimer(hwnd, kDisplayTimer);  // 반복하지 않고 한 번만
                if (!ReattachIfMonitorsChanged()) {
                    spdlog::debug("display settled: monitors unchanged");
                }
            } else if (wParam == kReloadTimer) {
                KillTimer(hwnd, kReloadTimer);  // 한 번만
                if (renderer_) {
                    spdlog::info("hot reload: files changed, recompiling");
                    renderer_->Push(render::ReloadWallpaper{});
                }
            }
            return 0;
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

}  // namespace underlay::app