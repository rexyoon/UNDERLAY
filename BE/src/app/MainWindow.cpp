#include "app/MainWindow.h"

#include <spdlog/spdlog.h>

#include <stdexcept>

#include "resource.h"

namespace underlay::app {
namespace {

constexpr wchar_t kClassName[] = L"UnderlayMainWindow";
constexpr wchar_t kTitle[] = L"UNDERLAY";

// 왼쪽 남색 → 오른쪽 보라 가로 그라데이션. COLOR16은 8비트 색을 << 8 한 값(0x0000~0xFF00)
void PaintGradient(HWND hwnd) {
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(hwnd, &ps);  // 빌린 DC: 같은 함수 안에서 EndPaint로 돌려준다
    RECT client{};
    GetClientRect(hwnd, &client);
    TRIVERTEX vertices[2] = {
        {client.left, client.top, 0x1000, 0x1800, 0x4800, 0xFF00},
        {client.right, client.bottom, 0x7000, 0x2000, 0x9000, 0xFF00},
    };
    GRADIENT_RECT rect{0, 1};
    GradientFill(dc, vertices, 2, &rect, 1, GRADIENT_FILL_RECT_H);
    EndPaint(hwnd, &ps);
}

}  // namespace

MainWindow::MainWindow(HINSTANCE instance) : instance_(instance) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;  // 크기가 바뀌면 전체를 다시 그린다
    wc.lpfnWndProc = &MainWindow::WndProc;
    wc.hInstance = instance_;
    wc.hIcon = LoadIconW(instance_, MAKEINTRESOURCEW(IDI_APP_ICON));
    wc.hIconSm = wc.hIcon;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;  // 배경은 WM_PAINT가 전부 칠한다
    wc.lpszClassName = kClassName;
    if (RegisterClassExW(&wc) == 0) {
        throw std::runtime_error("RegisterClassExW failed");
    }

    // 테두리 없는 팝업. 작업 표시줄에 안 뜨고(TOOLWINDOW) 포커스를 뺏지 않는다(NOACTIVATE).
    // 크기·위치는 DesktopHost가 붙일 때 정한다. 마지막 인자 this: WM_NCCREATE에서 꺼내 창과 이 객체를 잇는다
    hwnd_ = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassName, kTitle, WS_POPUP,
                            0, 0, 0, 0, nullptr, nullptr, instance_, this);
    if (hwnd_ == nullptr) {
        throw std::runtime_error("CreateWindowExW failed");
    }
    spdlog::info("main window created");
}

MainWindow::~MainWindow() {
    if (hwnd_ != nullptr) {
        DestroyWindow(hwnd_);
    }
    UnregisterClassW(kClassName, instance_);
}

void MainWindow::Show(int showCommand) {
    ShowWindow(hwnd_, showCommand);
    UpdateWindow(hwnd_);
}

LRESULT CALLBACK MainWindow::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        const auto* create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        auto* window = static_cast<MainWindow*>(create->lpCreateParams);
        window->hwnd_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
    }

    auto* self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (self == nullptr) {
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    return self->HandleMessage(message, wParam, lParam);
}

LRESULT MainWindow::HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT:
            PaintGradient(hwnd_);
            return 0;
        case WM_DESTROY:
            spdlog::info("main window destroyed");
            SetWindowLongPtrW(hwnd_, GWLP_USERDATA, 0);
            hwnd_ = nullptr;  // 창은 이미 사라지는 중: 소멸자가 두 번 닫지 않게
            // 앱 종료는 App이 정한다. 탐색기가 재시작하면 이 창이 부모와 함께 사라지는데, 그때 앱이 꺼지면 안 된다
            return 0;
        default:
            return DefWindowProcW(hwnd_, message, wParam, lParam);
    }
}

}  // namespace underlay::app