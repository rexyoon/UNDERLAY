#include "core/FileWatcher.h"

#include <spdlog/spdlog.h>

#include <array>
#include <cstddef>
#include <exception>
#include <stdexcept>

namespace underlay::core {

FileWatcher::FileWatcher(const std::filesystem::path& folder, HWND target, UINT message)
    : target_(target), message_(message) {
    // 폴더를 "목록 읽기" 권한으로 연다. 편집기가 파일을 쓰고 지울 수 있게 공유를 모두 열어 둔다
    const HANDLE directory =
        CreateFileW(folder.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
    if (directory == INVALID_HANDLE_VALUE) {  // 실패 값이 nullptr가 아니다 → reset 전에 확인
        throw std::runtime_error("CreateFileW (watch folder) failed");
    }
    directory_.reset(directory);
    stop_.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));     // 수동 리셋, 꺼진 채로 시작
    changed_.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));  // OVERLAPPED용 (수동 리셋)
    if (!stop_ || !changed_) {
        throw std::runtime_error("CreateEventW (watcher) failed");
    }
    thread_ = std::thread(&FileWatcher::Run, this);
}

FileWatcher::~FileWatcher() {
    SetEvent(stop_.get());
    thread_.join();
}

void FileWatcher::Run() {
    try {
        // 운영체제가 변경 목록을 써 넣는 곳. FILE_NOTIFY_INFORMATION은 DWORD 경계에 맞아야 한다
        alignas(DWORD) std::array<std::byte, 4096> buffer{};
        while (true) {
            OVERLAPPED overlapped{};
            overlapped.hEvent = changed_.get();
            // 비동기로 "다음 변경을 알려 줘"를 걸어 두고 바로 돌아온다
            if (!ReadDirectoryChangesW(directory_.get(), buffer.data(), static_cast<DWORD>(buffer.size()), TRUE,
                                       FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE, nullptr,
                                       &overlapped, nullptr)) {
                spdlog::error("watcher: ReadDirectoryChangesW failed ({})", GetLastError());
                return;
            }
            const HANDLE waits[] = {stop_.get(), changed_.get()};
            const DWORD which = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            if (which != WAIT_OBJECT_0 + 1) {
                // 멈춤(또는 대기 실패): 걸어 둔 요청을 취소하고, 운영체제가 buffer를 다 놓을 때까지 기다린다
                CancelIoEx(directory_.get(), &overlapped);
                DWORD ignored = 0;
                GetOverlappedResult(directory_.get(), &overlapped, &ignored, TRUE);
                return;
            }
            DWORD bytes = 0;  // 0이면 목록이 buffer보다 커서 넘친 것 — 그래도 "바뀌었다"는 맞다
            if (GetOverlappedResult(directory_.get(), &overlapped, &bytes, FALSE)) {
                PostMessageW(target_, message_, 0, 0);  // 어떤 파일인지는 안 보낸다: 지금 패키지를 다시 컴파일할 뿐
            }
        }
    } catch (const std::exception& e) {  // 스레드 밖으로 예외가 나가면 프로그램이 죽는다
        spdlog::error("watcher: thread failed: {}", e.what());
    }
}

}  // namespace underlay::core