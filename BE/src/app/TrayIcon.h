#pragma once
#include<windows.h>
#include<shellapi.h>
namespace underlay::app {
	class TrayIcon {
public:
	TrayIcon(HWND owner, UINT callbackMessage, HICON icon);
    ~TrayIcon();
        TrayIcon(const TrayIcon&) = delete;
    TrayIcon& operator=(const TrayIcon&) = delete;
	bool Add();
	void Remove();
        void ShowBalloon(const wchar_t* title, const wchar_t* text);
        void ShowMenu(HINSTANCE instance, bool paused);  // paused면 "일시정지"에 체크 표시
private:
        NOTIFYICONDATAW MakeData(UINT flags) const;
        HWND owner_ = nullptr;
        UINT callbackMessage_ = 0;
        HICON icon_ = nullptr;
        bool added_ = false;
	};
}