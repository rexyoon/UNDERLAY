# TYPING_LOG

빌드·테스트를 통과한, 내가 직접 친 C++ 파일 기록. "이 파일은 복사로" 예외로 넘어간 파일은 표시한다.

| 날짜 | 파일 | 줄 수 | 이 파일에서 배운 C++ 개념 |
|---|---|---|---|
| 2026-11-26 | BE/src/core/Log.h | 6 | `#pragma once`, 중첩 네임스페이스 `underlay::core`, 헤더에는 선언만 |
| 2026-11-26 | BE/src/core/Log.cpp | 54 | 익명 네임스페이스(파일 안 전용), Windows가 준 메모리를 `CoTaskMemFree`로 돌려주기, `std::filesystem::path`의 `/` 연산자, `constexpr` |
| 2026-11-26 | BE/src/app/MainWindow.h | 21 | `explicit` 생성자, `= delete`로 복사 막기, 멤버 기본값(`= nullptr`), `static` 멤버 함수(WndProc) |
| 2026-11-26 | BE/src/app/MainWindow.cpp | 83 | 생성자 초기화 목록, RAII(소멸자가 창·클래스 정리), `this`를 `GWLP_USERDATA`에 묶는 패턴, `static_cast` vs `reinterpret_cast`, `switch` fall-through |
| 2026-11-26 | BE/src/core/ThrowIfFailed.h | 20 | 헤더에 본문을 둘 때 `inline`(ODR), `[[noreturn]]`, `std::format`, HRESULT·`GetLastError`로 실패 알리기 |
| 2026-11-26 | BE/src/core/StringConvert.h | 8 | `std::string_view`(빌려 보기, 소유하지 않음), 헤더에서 Windows 헤더 숨기기 |
| 2026-11-26 | BE/src/core/StringConvert.cpp | 54 | Win32 "두 번 부르기"(길이 묻기 → 채우기), `size_t`↔`int` 경계와 `numeric_limits`, 쓰기 가능한 `data()`, NUL 대신 길이로 넘기기 |
| 2026-11-26 | BE/src/app/Main.cpp | 37 | `wWinMain`, 메시지 루프, 스택 객체의 수명(스코프 끝에서 소멸), 이름 없는 매개변수(C4100 회피), 예외를 `const&`로 잡기 |
| 2026-11-27 | BE/src/core/Win32Handle.h | 23 | `unique_ptr` + 사용자 삭제자(함수 객체 `operator()`), `std::remove_pointer_t`, `using` 타입 별칭, `noexcept` (8줄 `perator` "고쳐줘"로 수정) |
| 2026-11-27 | BE/src/desktop/IWindowTree.h | 19 | 순수 가상 함수(`= 0`)로 만든 인터페이스, 가상 소멸자, `operator== = default`, `inline constexpr` 상수 |
| 2026-11-27 | BE/src/desktop/LayoutDetector.h | 9 | `enum class`(범위 있는 열거형), 인터페이스를 `const&`로 받기 |
| 2026-11-27 | BE/src/desktop/LayoutDetector.cpp | 22 | `std::optional`의 `if (!opt)`·`*opt`·`has_value()`, `switch` 뒤 기본 반환 (20줄 `;` "고쳐줘"로 수정) |
| 2026-11-27 | BE/src/desktop/Win32WindowTree.h | 18 | `final`·`override`, `static` 변환 함수, 집합체 중괄호 초기화 `WindowRef{...}`, `reinterpret_cast` (6·10·11·12·14·15줄 "고쳐줘"로 수정 — IntelliSense 자동 완성 주의) |
| 2026-11-27 | BE/src/desktop/Win32WindowTree.cpp | 99 | `EnumWindows` 콜백에 캡처 없는 람다 + `LPARAM` 상태 포인터, `FindWindowExW`, `GetWindowLongPtrW`, 재귀 함수로 창 트리 훑기 |
| 2026-11-27 | BE/src/desktop/DesktopHost.h | 30 | 한 클래스를 두 .cpp에 나눠 정의(링커가 합침), 빌린 `HWND`의 주인·수명, `static` 멤버는 정의 쪽에서 `static` 생략 (8·10·15줄 "고쳐줘"로 수정 — 15줄은 IntelliSense가 `DestroyAcceleratorTable`로 바꿈) |
| 2026-11-27 | BE/src/desktop/DesktopHost.cpp | 95 | `if` 조건 안에서 변수 선언, `& ~static_cast<LONG_PTR>(...)` 비트 끄기, `MapWindowPoints`로 RECT(=POINT 2개) 좌표 바꾸기, `SetWindowPos`의 insertAfter로 Z 순서 정하기 (차이 없음, 주석 생략) |
| 2026-11-27 | BE/src/desktop/DesktopHostCheck.cpp | 36 | `const` 멤버 함수는 선언·정의 둘 다 `const`, `GetAncestor(GA_PARENT)` vs `GetParent`, 쓰기 가능한 `std::wstring::data()` (2·6·11·34줄 "고쳐줘"로 수정 — 11줄은 `HWND__::unused` 자동 완성) |
| 2026-11-27 | BE/src/app/SingleInstance.h | 15 | `unique_ptr` 멤버가 있으면 복사가 저절로 막힘(`= delete` 없이), `static` 멤버 함수 (10줄 `()l` "고쳐줘"로 수정) |
| 2026-11-27 | BE/src/app/SingleInstance.cpp | 32 | 이름 있는 뮤텍스 `CreateMutexW` + `ERROR_ALREADY_EXISTS`, `GetLastError`는 바로 읽기, 함수 안 `static` 한 번 초기화(Kotlin `by lazy`) (차이 없음, 주석 생략) |
| 2026-11-27 | BE/src/app/TrayIcon.h | 22 | `<shellapi.h>`는 `WIN32_LEAN_AND_MEAN`이 빼서 따로 include, 빌린 `HWND`·`HICON` (차이 없음, 주석 생략) |
| 2026-11-27 | BE/src/app/TrayIcon.cpp | 73 | `Shell_NotifyIconW` ADD·DELETE·MODIFY·SETVERSION, 비트 OR 플래그, `wcscpy_s` 배열 오버로드, `LoadMenuW`↔`DestroyMenu` 짝 (차이 없음, 주석 생략) |
| 2026-11-27 | BE/src/app/App.h | 38 | `static constexpr` 클래스 상수(Kotlin `const val`), 멤버 선언 순서 = 생성 순서·소멸은 역순 (19줄 `int Run;` → 멤버 변수가 됨, "고쳐줘"로 수정) |
| 2026-11-27 | BE/src/app/App.cpp | 67 | 생성자 예외 시 소멸자는 안 불리고 다 만든 멤버만 정리, 소멸자에서 `reset()`으로 순서 직접 정하기, 대입은 오른쪽 먼저 계산 (차이 없음, 주석 생략) |
| 2026-11-27 | BE/src/app/AppMessages.cpp | 66 | 콜백 경계에서 `try/catch`, 등록 메시지는 실행 중 정해져 `case`에 못 씀 → `if` 먼저, `LOWORD(lParam)` (차이 없음) |
| 2026-11-30 | BE/src/spike/D3DSpike.cpp | 94 | COM과 `ComPtr`(참조 횟수, 선언 역순 Release), 출력 인자 `&ptr` vs 빌려주기 `.Get()`, `IID_PPV_ARGS`, D3D11 장치·컨텍스트·플립 스왑체인·RTV, `PeekMessageW` 루프와 `Present(1, 0)` (19·30·32~33·46·50·51·58·60·62·68줄 "고쳐줘"로 수정 — 32~33줄 여분의 `}`가 함수를 일찍 닫음, 62줄 `&&`) |
| 2026-11-30 | BE/src/core/CommandQueue.h | 74 | 템플릿은 헤더에 전부, `std::mutex`+`lock_guard`(synchronized), `condition_variable::wait_for`와 조건 람다(가짜 깨어남), `unique_lock`, `std::move`로 주인 넘기기, `mutable`, CTAD (차이 없음, 주석 생략) |
| 2026-11-30 | BE/src/monitor/MonitorInfo.h | 29 | 순수 로직용 `Rect`(windows.h 없이), C++20 `operator== = default`, 집합체 멤버 순서 (차이 없음) |
| 2026-11-30 | BE/src/monitor/VirtualScreen.h | 28 | 클래스 없는 자유 함수, `const std::vector<T>&`로 복사 없이 읽기 (차이 없음) |
| 2026-11-30 | BE/src/monitor/VirtualScreen.cpp | 48 | `std::find_if`+참조 캡처 람다, 반복자 `&*it`로 빌린 포인터, `std::min`/`max`, 포인터 비교 vs 값 비교(`*now != old`) (6·16·17·27·33~37줄 "고쳐줘"로 수정 — 33줄 `strtold`, 34줄 SAL 매크로 `_Pre_unknown_`은 IntelliSense 자동 완성) |
| 2026-11-30 | BE/src/monitor/MonitorManager.h | 22 | 헤더에 windows.h를 숨기기, const 참조로 빌려주는 접근자 (차이 없음) |
| 2026-11-30 | BE/src/monitor/MonitorManager.cpp | 69 | `EnumDisplayMonitors` 콜백+LPARAM 상태, `MONITORINFOEXW`·`cbSize`, `GetDpiForMonitor`, `EDD_GET_DEVICE_INTERFACE_NAME`로 변하지 않는 id, `std::move` 앞에서 비교 (50·53줄 로그 문구 "고쳐줘"로 수정) |
| 2026-11-30 | BE/src/monitor/MonitorWindow.h | 24 | `UniqueWindow` 멤버로 복사 자동 금지, `.get()`으로 핸들 빌려주기, 받은 값을 복사해 들고 있기 (차이 없음) |
| 2026-11-30 | BE/src/monitor/MonitorWindow.cpp | 30 | 여러 창이 함께 쓰는 창 클래스(`ERROR_CLASS_ALREADY_EXISTS`는 성공으로), `DefWindowProcW`를 창 프로시저로, `GetStockObject(BLACK_BRUSH)`(주인은 Windows) (3줄 `ThrowIfFalied.h`, 15·24·26줄 문구 "고쳐줘"로 수정) |
| 2026-12-01 | BE/src/render/Device.h | 17 | `Microsoft::WRL::ComPtr`로 COM 객체 주인 되기(소멸 때 Release), 복사 금지, `.Get()`으로 빌려주기 (차이 없음) |
| 2026-12-01 | BE/src/render/Device.cpp | 49 | `D3D11CreateDevice`와 디버그 레이어 플래그 시도 후 대체, `#ifdef _DEBUG`, `ID3D11Debug::ReportLiveDeviceObjects`로 누수 보고 (차이 없음) |
| 2026-12-01 | BE/src/render/SwapTarget.h | 16 | 빌린 HWND와 소유한 ComPtr 섞어 들기, 배열 매개변수 `const float color[4]` (차이 없음) |
| 2026-12-01 | BE/src/render/SwapTarget.cpp | 29 | `QueryInterface`→`GetAdapter`→`GetParent`로 장치를 만든 팩토리 찾기, `CreateSwapChainForHwnd`(FLIP_DISCARD), `MakeWindowAssociation`, 백 버퍼로 RTV 만들기 (차이 없음) |
| 2026-12-01 | BE/src/render/RenderCommand.h | 14 | `std::variant`로 "셋 중 하나" 명령 타입 만들기(Kotlin sealed class와 비슷) (14줄 `ReOpenFile` 자동 완성 "고쳐줘"로 수정) |
| 2026-12-01 | BE/src/render/RenderThread.h | 20 | 멤버 선언 순서 = 생성 순서(큐가 스레드보다 먼저), `std::thread` 멤버와 소멸자 join (차이 없음) |
| 2026-12-01 | BE/src/render/RenderThread.cpp | 98 | 멤버 함수 포인터로 스레드 시작, `std::get_if`로 variant 분기, `sleep_until`로 60fps 맞추기와 밀림 재설정, 스레드 경계 try/catch, 장치보다 스왑체인 먼저 정리 (19·23·45·52·96줄 "고쳐줘"로 수정 — 52줄 `nextafter`는 `std::nextafter` 자동 완성) |
| 2026-12-01 | BE/src/core/Paths.h | 9 | `std::filesystem::path` 반환, 고쳐서 돌려줄 문자열은 값으로 받기, 이름 없는 namespace는 헤더에 쓰지 않는다 (5줄 `namespace {` → "고쳐줘"로 `namespace underlay::core {`) |
| 2026-12-01 | BE/src/core/Paths.cpp | 36 | `GetModuleFileNameW`에 `std::wstring::data()` 빌려주고 잘리면 두 배로 다시, `path / L"shaders"`, `GetEnvironmentVariableW`, `find`/`replace` 반복 (차이 없음) |
| 2026-12-01 | BE/src/render/FullscreenPass.h | 18 | 셰이더 2개+상수 버퍼를 ComPtr로 소유, 경로는 const 참조로 빌리기 (차이 없음) |
| 2026-12-01 | BE/src/render/FullscreenPass.cpp | 82 | `D3DCompileFromFile`→`ID3DBlob`→`CreateVertexShader`/`CreatePixelShader`, 상수 버퍼와 `static_assert`(16바이트 배수), `Map(WRITE_DISCARD)`, 정점 버퍼 없는 `Draw(3, 0)` (차이 없음) |
| 2026-12-02 | BE/src/library/PropertyValue.h | 32 | 순수 로직 구조체, `std::variant<float, Color>`, C++20 `operator== = default` (차이 없음) |
| 2026-12-02 | BE/src/library/Package.h | 43 | `std::optional`(Kotlin `T?`)로 결과 담기, `std::function`으로 "파일 있나?"를 바꿔 끼우기, 예외 대신 오류 목록 (차이 없음) |
| 2026-12-02 | BE/src/library/PackageJson.h | 19 | 라이브러리 안에서만 쓰는 내부 헤더(json을 밖에 숨기기), `ordered_json`(LinkedHashMap처럼 순서 유지), 타입 별칭 `using` (차이 없음) |
| 2026-12-02 | BE/src/library/PropertyLayout.h | 30 | 헤더의 `constexpr int`(Kotlin `const val`), 고정 크기 `std::array` (차이 없음) |
| 2026-12-02 | BE/src/library/Package.cpp | 86 | `json::parse(..., false)`로 예외 없는 파싱, `value("key", 기본값)`, if 안 초기화문, `std::move`로 결과 넘기기 (줄바꿈만 다름) |
| 2026-12-02 | BE/src/library/PropertyParse.cpp | 92 | `isdigit`에 `unsigned char`로 넣기, `std::from_chars`와 구조 분해, optional로 "실패하면 없음" 돌려주기 (줄바꿈만 다름) |
| 2026-12-02 | BE/src/library/PropertyLayout.cpp | 75 | `std::string` + 글자 상수 연결 규칙, `std::get_if`로 variant 빌려 보기, `{}` 0 초기화 (12줄 `SlotNeeded` → 링크 오류감, 41·45줄 문자열 공백 → 테스트가 잡음, "고쳐줘"로 수정) |
| 2026-12-02 | BE/src/wallpaper/FrameInput.h | 13 | 헤더의 `inline constexpr` 상수, `std::array<float, N> x{}`로 0 채우기, `0.0f` float 리터럴 (코드 차이 없음, 주석 생략) |
| 2026-12-02 | BE/src/wallpaper/FrameConstants.h | 33 | `alignas(16)`로 GPU 16바이트 정렬 맞추기, `static_assert`·`offsetof`로 352바이트 배치를 컴파일 때 못 박기, 헤더 안 `inline` 함수 (24줄 `kPropertyFloat` → 선언 안 된 이름, 4줄 `<>` → `""`, "고쳐줘"로 수정) |
| 2026-12-03 | BE/src/render/ShaderCompiler.h | 18 | 결과 구조체 + `bool Ok() const`, 실패할 수 있는 읽기는 `std::optional`, `ComPtr<ID3DBlob>` 돌려주기 (3줄 `<wrl.client.h>` → "고쳐줘"로 수정) |
| 2026-12-03 | BE/src/wallpaper/IWallpaper.h | 32 | 순수 가상 함수(`= 0`)로 만든 인터페이스, 가상 소멸자, 다른 네임스페이스의 앞쪽 선언 (15줄 이름 빠짐, 클래스 본문에 ShaderWallpaper 내용이 들어감 → "고쳐줘"로 수정) |
| 2026-12-03 | BE/src/wallpaper/ShaderWallpaper.h | 32 | `final : public` 상속, `override`, `const override` 순서, ComPtr 멤버로 GPU 자원 소유 (private 멤버 빠짐 → "고쳐줘"로 수정) |
| 2026-12-03 | BE/src/render/ShaderCompiler.cpp | 75 | `ifstream` + `istreambuf_iterator`로 파일 통째로 읽기, `starts_with`로 BOM 떼기, `D3DCompile`로 문자열 컴파일 (줄바꿈만 다름) |
| 2026-12-03 | BE/src/wallpaper/ShaderWallpaper.cpp | 110 | 실패하면 먼저 return해서 이전 셰이더 유지, `std::move`로 ComPtr 바꿔 끼우기, `Map(WRITE_DISCARD)` + `memcpy`로 상수 버퍼 채우기, 안 쓰는 매개변수 `/*이름*/` (차이 없음) |
| 2026-12-04 | BE/src/library/PackageLoader.h | 16 | 값으로 들고 있는 멤버(`Package package`)는 앞쪽 선언으로 안 되고 헤더 전체가 필요, 결과를 구조체 둘로 묶어 돌려주기 (11줄 `LoadRepost` → 미리 받은 허락으로 수정) |
| 2026-12-04 | BE/src/library/PackageLoader.cpp | 74 | `std::error_code`로 예외 없이 파일 시스템 다루기, `directory_iterator::increment(ec)`, `std::ranges::sort`, 람다 참조 캡처 `[&folder]`, `std::move(*optional)`로 값 꺼내기 (차이 없음) |
| 2026-12-07 | BE/src/core/FileWatcher.h | 21 | 스레드·핸들의 주인이라 복사 금지(`= delete`), 스레드가 쓰는 멤버보다 `std::thread`를 뒤에 선언 (주석 생략, 코드 차이 없음) |
| 2026-12-07 | BE/src/core/FileWatcher.cpp | 67 | `OVERLAPPED` 비동기 I/O, `WaitForMultipleObjects`로 멈춤·변경 둘 중 먼저 오는 것 기다리기, `CancelIoEx` 뒤 버퍼를 놓을 때까지 기다리기, 다른 스레드에서 `PostMessageW`, `INVALID_HANDLE_VALUE`와 `nullptr` 실패 값 구분 (줄바꿈만 다름) |
| 2026-12-08 | BE/src/render/DebugOverlay.h | 16 | 헤더에는 `<d3d11.h>`만 두고 ImGui는 .cpp에서만 include(링크도 PRIVATE), 빌린 포인터 멤버(`context_`)는 주인을 주석으로 밝히기 (주석 생략, 한 줄로 합친 선언, 코드 차이 없음) |
| 2026-12-08 | BE/src/render/DebugOverlay.cpp | 52 | 즉시 모드 UI(매 프레임 `NewFrame`→`Begin`…`End`→`Render`→`RenderDrawData`), 던지는 생성자는 소멸자가 안 불리므로 직접 정리, 형식 문자열에 남의 글을 넣지 않기(`"%s"`), 피벗 `ImVec2(1,0)`로 오른쪽 위 고정 (3줄 `imhui` 오타·18·49줄 `Dx11` 대소문자 → 빌드 오류감, 38줄 `SetNextWindowSize` 중복으로 `SetNextWindowBgAlpha` 빠짐 → "고쳐줘"로 수정) |
