#include "app/TrayIcon.h"

#include <spdlog/spdlog.h>

#include "resource.h"

namespace underlay::app {
namespace {

constexpr UINT kIconId = 1;
}  
TrayIcon::TrayIcon(HWND owner, UINT callbackMessage, HICON icon)
    : owner_(owner), callbackMessage_(callbackMessage), icon_(icon) {}

TrayIcon::~TrayIcon() { Remove(); }

NOTIFYICONDATAW TrayIcon::MakeData(UINT flags) const {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = owner_; 
    data.uID = kIconId;
    data.uFlags = flags;
    return data;
}

bool TrayIcon::Add() {
    NOTIFYICONDATAW data = MakeData(NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP);
    data.uCallbackMessage = callbackMessage_;
    data.hIcon = icon_;
    wcscpy_s(data.szTip, L"UNDERLAY");
    Shell_NotifyIconW(NIM_DELETE, &data);
    if (!Shell_NotifyIconW(NIM_ADD, &data)) {
        spdlog::warn("tray icon: NIM_ADD failed");
        return false;
    }
    data.uVersion = NOTIFYICON_VERSION_4;
    if (!Shell_NotifyIconW(NIM_SETVERSION, &data)) {
        spdlog::warn("tray icon: NIM_SETVERSION failed, clicks will arrive as old-style messages");
    }
    added_ = true;
    spdlog::info("tray icon added");
    return true;
}

void TrayIcon::Remove() {
    if (!added_) {
        return;
    }
    NOTIFYICONDATAW data = MakeData(0);
    Shell_NotifyIconW(NIM_DELETE, &data);
    added_ = false;
}

void TrayIcon::ShowBalloon(const wchar_t* title, const wchar_t* text) {
    NOTIFYICONDATAW data = MakeData(NIF_INFO);
    wcscpy_s(data.szInfoTitle, title);
    wcscpy_s(data.szInfo, text);
    data.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

void TrayIcon::ShowMenu(HINSTANCE instance, bool paused) {
    HMENU menu = LoadMenuW(instance, MAKEINTRESOURCEW(IDR_TRAY_MENU));
    if (menu == nullptr) {
        spdlog::warn("tray icon: LoadMenuW failed");
        return;
    }
    CheckMenuItem(menu, ID_TRAY_PAUSE, MF_BYCOMMAND | (paused ? MF_CHECKED : MF_UNCHECKED));
    POINT cursor{};
    GetCursorPos(&cursor);
    // 커서 밑의 창(숨겨진 아이콘 칸 또는 작업 표시줄)은 메뉴보다 위층이라, 겹치면 클릭을 가로챈다 → 그 창을 피해서 띄운다
    TPMPARAMS avoid{};
    avoid.cbSize = sizeof(avoid);
    if (const HWND under = GetAncestor(WindowFromPoint(cursor), GA_ROOT); under != nullptr) {
        GetWindowRect(under, &avoid.rcExclude);
    }
    const BOOL foreground = SetForegroundWindow(owner_);
    // TPM_RETURNCMD: 고른 항목 ID를 반환값으로 받는다(0 = 아무것도 안 고르고 닫힘). WM_COMMAND는 직접 보낸다
    // TPM_VERTICAL: 피할 영역과 겹치면 세로 방향(위쪽)으로 먼저 비켜 선다
    const UINT command = static_cast<UINT>(TrackPopupMenuEx(
        GetSubMenu(menu, 0), TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_VERTICAL | TPM_RETURNCMD, cursor.x, cursor.y,
        owner_, &avoid));
    spdlog::debug("tray menu: cursor ({},{}), avoid ({},{})-({},{}), foreground {}, command {}", cursor.x, cursor.y,
                 avoid.rcExclude.left, avoid.rcExclude.top, avoid.rcExclude.right, avoid.rcExclude.bottom,
                 foreground != 0, command);
    PostMessageW(owner_, WM_NULL, 0, 0);
    DestroyMenu(menu);
    if (command != 0) {
        PostMessageW(owner_, WM_COMMAND, command, 0);
    }
}
}  