# PROGRESS

## 현재 Phase
Phase 3 (셰이더 배경) — 2026-12-02 승인, 2026-12-08 **완료**
- 다음: Phase 4 (docs/prompts/phase-4.md, 영상·이미지 배경 → M2) — 실행 계획부터
- 이전: Phase 2 (Direct3D와 멀티 모니터) — 2026-12-02 완료 (보조 모니터 뽑기/꽂기 확인 하나만 못 함) · Phase 1 (바탕화면에 붙이기 → M1) — 2026-11-30 완료
- Phase 1 결정 (2026-11-26, 계획 승인 때):
  1. StringConvert: 잘못된 입력은 예외 없이 U+FFFD로 바꾼다
  2. LayoutDetectorTest 경우: CLASSIC→Classic, RAISED→Raised, Progman 없음→Unknown, 아이콘 호스트 뒤 WorkerW 없음→Unknown
  3. D3D 스파이크: 사용자가 직접 친다, 위치 BE/src/spike/, CMake에서 따로 켠다
  4. 종료 시 복구: SPI_GETDESKWALLPAPER로 읽은 같은 경로를 SPI_SETDESKWALLPAPER로 다시 적용 (레지스트리 저장 플래그 없음) — 승인됨
- 이전: Phase 0 (준비) — 2026-11-26 **완료** (커밋 518ab6e, CI success)

## 완료
- 2026-11-26 킥오프: CLAUDE.md, .claude/settings.json, .claude/hooks/typing-mode.mjs, docs/spec/ (01~07 + questions.md), docs/prompts/ (phase-0~9, always, checklist), docs/PROGRESS.md, docs/TYPING_LOG.md, docs/adr/
- 2026-11-26 훅 확인: Write 도구 → 막힘, Bash 도구 → 막힘, PowerShell 도구 → **막히지 않음** (docs/spec/questions.md Q1)
- 2026-11-26 Q1 반영: 훅이 PowerShell 도구도 검사. 재확인 결과 Write·Bash·PowerShell 모두 막힘
- 2026-11-26 Q2 반영: 테스트 파일(tests/)은 Claude가 작성. 훅의 Write 검사는 src/만, 셸 차단은 src·tests 유지
- 2026-11-26 저장소 구조를 BE/(C++ 앱)·FE/(배경 콘텐츠·웹)로 나눔 (questions.md Q8)
- 2026-11-26 Phase 0 — Claude가 만든 파일:
  - BE/: CMakeLists.txt(underlay_core·underlay.exe·underlay_tests, 없는 파일이 있는 타깃은 건너뜀), CMakePresets.json, vcpkg.json(spdlog, gtest), .clang-format
  - BE/resources/: app.manifest(Per-Monitor V2, UTF-8), app.rc(아이콘·버전 정보), resource.h(IDI_APP_ICON), app.ico(임시)
  - BE/tests/SmokeTest.cpp
  - .gitignore, README.md, .github/workflows/ci.yml, docs/adr/001~003
  - 빈 폴더: BE/src/{app,core,desktop,monitor,render,wallpaper,audio,policy,library,ui}, BE/shaders, BE/sql, BE/installer, FE/wallpapers, FE/bridge
- 2026-11-26 Phase 0 — 사용자가 친 C++ 파일 5개 (TYPING_LOG.md에 기록):
  - BE/src/core/Log.h (5줄 오타 "고쳐줘"로 수정), Log.cpp (차이 없음)
  - BE/src/app/MainWindow.h (18줄 instance_ "고쳐줘"로 수정), MainWindow.cpp (차이 9곳 → 사용자가 고침)
  - BE/src/app/Main.cpp (15줄 whiel "고쳐줘"로 수정. GetMessage·"code{}" 띄어쓰기는 그대로)
- 2026-11-26 첫 빌드: Visual Studio 2026 Insiders(18, MSVC 19.52, SDK 10.0.26100), VS 내장 vcpkg. 구성(vcpkg 설치 3.3분) → 빌드 경고 0 → ctest 3/3 통과
- 2026-11-26 Phase 0 완료 조건 확인:
  - [x] Visual Studio에서 BE 폴더 열고 F5 → 빈 창이 뜨고 닫힌다 (사용자 확인)
  - [x] ctest 3/3 통과 · %LOCALAPPDATA%\UNDERLAY\logs\underlay.log 생성 (started / starting / main window created / destroyed / exiting, 종료 코드 0)
  - [x] CI 초록불 — 518ab6e(C++ 5파일 포함) GitHub Actions run 45759330150 success
  - [x] 훅 확인: src에 새 .cpp 쓰기 시도가 Write·Bash·PowerShell 모두 막힘 (킥오프 때 확인)
  - [x] TYPING_LOG.md에 이번 Phase 파일 5개 기록
- 2026-11-30 **Phase 1 완료 보고**
  - 직접 친 C++ 20파일 (core 4, desktop 8, app 7, spike 1) + Main.cpp·MainWindow.cpp는 승인한 diff로 수정. 모두 TYPING_LOG에 기록
  - Claude가 만든 것: tests/StringConvertTest.cpp(7), tests/FakeWindowTree.h, tests/LayoutDetectorTest.cpp(5), CMake(underlay_desktop, 앱 목록, `UNDERLAY_BUILD_SPIKE` 옵션), 트레이 메뉴 리소스(app.rc·resource.h), ADR 004
  - 완료 조건:
    - [x] 아이콘 뒤 그라데이션, 아이콘 클릭·드래그 정상 (2026-11-27 사용자 확인)
    - [x] 디버그 로그에 감지 구조(RAISED)와 창 트리
    - [x] 탐색기 재시작 → 5초 안에 다시 보임(실제 약 1초), 트레이 아이콘 복구 (2026-11-30 11:27)
    - [x] 트레이 "종료" → 원래 배경, 잔상 없음 (`detached, wallpaper re-applied`)
    - [x] LayoutDetectorTest 5, StringConvertTest 7 통과 (ctest 15/15, 경고 0)
    - [x] Direct3D 스파이크 결과 기록 → docs/adr/004-hwnd-flip-swapchain.md (RAISED에서 HWND 플립 스왑체인 보임, 751프레임/10초, DComp 불필요)
  - 확인 못 한 것: 두 번 실행 때 풍선 알림이 화면에 보이는지(알림 도착은 로그로 확인), CLASSIC 구조(이 PC에 없음)
  - 커밋: 74ff63a(단위 1~4), 89c472f(단위 5), ba02cf4(단위 6·ADR 004) — origin main push, CI 초록불 (GitHub Actions run 46356078904 success)
- 2026-12-02 **Phase 2 완료 보고**
  - 직접 친 C++ 19파일 (core 3: CommandQueue.h·Paths.h/.cpp, monitor 7, render 9) — 모두 TYPING_LOG에 기록. 기존 파일(App·AppMessages·Main·DesktopHost·TrayIcon·SwapTarget·RenderThread 등)은 승인한 diff로 Claude가 수정. MainWindow.h/.cpp는 MonitorWindow로 대체해 삭제
  - Claude가 만든 것: tests/CommandQueueTest.cpp(6), tests/VirtualScreenTest.cpp(7), shaders/fullscreen_vs.hlsl·test_pattern_ps.hlsl, CMake(underlay_monitor·underlay_render 라이브러리, 셰이더 복사 타깃 underlay_shaders), app.rc "일시정지", ADR 005
  - 완료 조건:
    - [x] 모니터 2대에서 각각 패턴이 움직임 (단위 6, 2026-12-01 16:18 사용자 눈 확인)
    - [ ] **보조 모니터 뽑았다 꽂으면 자동 복구 — 확인 못 함.** 사용자가 지금 모니터를 끊을 수 없어 넘어가기로 결정(2026-12-02). 같은 경로(모니터 목록 비교 → 다시 붙이기)는 배율 변경으로 확인함 → 백로그
    - [x] 배율 100% / 150%에서 흐리지 않음 — 5초 점검이 배율 변경을 감지해 다시 붙임(dpi 144/96), PerMonitorV2라 물리 픽셀 그대로 (단위 7)
    - [x] 렌더 스레드 종료·재시작 때 누수 경고 없음 — D3D Live 보고에 ID3D11Device 하나뿐 (단위 5 종료, 단위 7 재시작 2번)
    - [x] 테스트 통과 ctest 28/28, 빌드 경고 0 · 프레임 박자 ADR 005 확정(timer 기본)
  - 알게 된 것: 배율만 바꾸면 숨은 창에 알림이 오지 않는다 / 스레드 하나가 두 모니터에 Present하면 가장 느린 모니터 속도로 끌려간다 / Git Bash로 `\\localhost` 로그를 읽으면 옛 내용이 보일 수 있다(PowerShell로 읽기)
  - 커밋: a7e8e72(단위 1~3), c9dec58(4), d0596dd(5), 2cb8b65(6), a0de0c7(7), b7a13ca(8), 14ad182(완료 보고) — origin main push, CI 초록불 (GitHub Actions run 46790054274 success)

- 2026-12-08 **Phase 3 완료 보고**
  - 직접 친 C++ 20파일 (library 9: PropertyValue·Package·PackageJson·PropertyParse·PropertyLayout·PackageLoader, wallpaper 5: FrameInput·FrameConstants·IWallpaper·ShaderWallpaper, render 4: ShaderCompiler·DebugOverlay, core 2: FileWatcher) — 모두 TYPING_LOG에 기록. 기존 파일(VirtualScreen·FullscreenPass·RenderCommand·RenderThread·Paths·App·AppMessages)은 승인한 diff로 Claude가 수정
  - Claude가 만든 것: tests/PackageTest(11)·PropertyLayoutTest(4)·FrameConstantsTest(3)·PackageLoaderTest(4)·FileWatcherTest(4), VirtualScreenTest에 커서 4개, shaders/prelude.hlsli·test_pattern_ps.hlsl 개정, FE/wallpapers 샘플 3개(aurora·noise-flow·ring-visualizer), app.rc "다음 배경", vcpkg.json(nlohmann-json, imgui[dx11-binding]), CMake(underlay_library, render에 wallpaper·imgui), ADR 006
  - 완료 조건:
    - [x] 샘플 3개가 두 모니터에서 돌고, 트레이 "다음 배경"으로 순환 (단위 4, 2026-12-04 사용자 눈 확인)
    - [x] 셰이더 오타 저장 → 이전 화면 유지 + 오른쪽 위 오류 상자, 고치고 저장 → 바로 반영 (단위 5·6, 2026-12-07·08 사용자 확인)
    - [x] 테스트 통과 ctest 58/58, 빌드 경고 0
  - 알게 된 것: UTF-8 BOM이 붙은 HLSL은 D3DCompile이 "Illegal character"로 실패 / ReadDirectoryChangesW는 처음 걸기 전의 변경을 놓친다 / ImGui의 `AlwaysAutoResize`는 TextWrapped와 같이 쓰면 줄바꿈이 안 된다(높이 0으로 대신)
  - 커밋: 4e52d3d(1), cc30b5e(2), 948ffa6(3), b705494(4), 0ced8cb(5), 단위 6·완료 보고는 이번 커밋

## Phase 1 진행 기록
- Phase 1 단위 1 (core 도구):
  - [1/18] core/ThrowIfFailed.h — 작성 완료, 대조 결과 코드 차이 없음 (주석 생략)
  - [2/18] core/StringConvert.h — 작성 완료, 대조 결과 코드 차이 없음 (주석 생략)
  - [3/18] core/StringConvert.cpp — 작성 완료, 대조 결과 차이 없음. Claude: CMake core 목록 추가, tests/StringConvertTest.cpp(7개) → 빌드 경고 0, ctest 10/10 통과
  - [4/18] core/Win32Handle.h — 작성 완료, 8줄 `perator()` → "고쳐줘"로 수정 (2026-11-27). 아직 include하는 곳이 없어 컴파일 확인은 단위 5에서
- Phase 1 단위 2 (감지)·단위 3 (진짜 창 트리) **완료** (2026-11-27): [5/18] IWindowTree.h, [6/18] LayoutDetector.h, [7/18] LayoutDetector.cpp, [8/18] Win32WindowTree.h, [9/18] Win32WindowTree.cpp + Main.cpp 시작 진단 diff (승인 → Claude가 적용)
  - 대조 차이 9곳 (LayoutDetector.cpp:20 `;`, Win32WindowTree.h:6·10·11·12·14·15 — IntelliSense 자동 완성 포함, Win32Handle.h:8) → "고쳐줘"로 Claude가 수정
  - Claude: tests/FakeWindowTree.h, tests/LayoutDetectorTest.cpp(5개), CMake에 underlay_desktop 정적 라이브러리·desktop 테스트 추가
  - 빌드 경고 0 → ctest 15/15 통과 (Smoke 3, StringConvert 7, LayoutDetector 5)
  - underlay.exe 실행 로그: `desktop layout: RAISED`. Progman ex=0x00200080(NOREDIRECTIONBITMAP 포함), 자식 SHELLDLL_DefView → SysListView32, rect (-2560,0)-(2560,1440) = 모니터 2대. Progman 안 WorkerW는 아직 없음(0x052C를 보내기 전이라 정상, 단위 4에서 확인). 최상위 WorkerW 15개는 모두 136×39 숨김 창
  - Claude 도구 프로세스에서 Progman이 안 보였던 것은 샌드박스 탓으로 판단 (실제 앱에서는 보임)

- Phase 1 단위 4 (바탕화면에 붙이기) 제시함 (2026-11-27): [10/19] desktop/DesktopHost.h(39), [11/19] desktop/DesktopHost.cpp(109), [12/19] desktop/DesktopHostCheck.cpp(42) + MainWindow.cpp·Main.cpp diff (2026-11-27 "diff 승인" → Claude가 적용, 초안과 동일. 세 파일 타이핑 대기)
  - 결정 (2026-11-27): DesktopHost.cpp가 143줄이라 붙이기 / 점검·복구 두 파일로 나눔 → 전체 18 → 19파일. Main.cpp에 DesktopHost를 임시 연결(단위 5에서 App으로 옮김), 그때까지 종료는 Shift+F5
  - 작성 완료 (2026-11-27): DesktopHost.cpp 코드 차이 없음(주석 생략). DesktopHost.h 3곳(8·10 `DescktopHost`, 15 `DestroyAcceleratorTable layout`), DesktopHostCheck.cpp 4곳(2 `spdlog.spdlog.h`, 6 `patrent_`, 11 `window_->unused`, 34 로그 오타) → "고쳐줘"로 Claude가 수정
  - Claude: CMake desktop 목록에 세 파일, underlay.exe에 Msimg32 → 빌드 경고 0, ctest 15/15 통과
  - F5 실행 4번 (2026-11-27 15:12~15:17): 모두 `attached: layout RAISED, parent 0x10148`. 첫 실행만 `sent 0x052C to Progman`(그 뒤엔 WorkerW가 이미 있어 생략 — 의도대로)
  - 창 트리 확인: UnderlayMainWindow가 Progman의 자식, visible, rect (0,0)-(2560,1440) = 주 모니터
  - 알게 된 것: Claude 도구 프로세스는 MSIX 가상화 때문에 %LOCALAPPDATA%\UNDERLAY를 사본으로 본다 → 진짜 로그는 `\\localhost\C$\Users\<이름>\AppData\Local\UNDERLAY\logs`로 읽음
  - 관찰: 이전 디버그 세션의 underlay.exe가 남아 2개가 동시에 붙어 있었음 → 단위 5 SingleInstance가 막을 것
  - [x] 사용자 눈 확인 (2026-11-27): 주 모니터 아이콘 뒤 그라데이션 보임, 아이콘 클릭·드래그 정상 → **단위 4 완료**

- Phase 1 단위 1~4 커밋 74ff63a (2026-11-27, push는 Phase 끝에)
- Phase 1 단위 5 (앱 뼈대) 제시함 (2026-11-27): [13/20] app/SingleInstance.h(23), [14/20] SingleInstance.cpp(38), [15/20] TrayIcon.h(31), [16/20] TrayIcon.cpp(81), [17/20] App.h(45), [18/20] App.cpp(72), [19/20] AppMessages.cpp(66) + Main.cpp·MainWindow.cpp diff (승인 대기)
  - 결정 (2026-11-27): App.cpp가 합치면 약 128줄이라 App.cpp / AppMessages.cpp로 나눔 → 전체 19 → 20파일 (D3D 스파이크는 [20/20])
  - 설계: 보이지 않는 최상위 "제어 창"이 트레이·TaskbarCreated·5초 타이머·두 번째 실행 알림(HWND_BROADCAST + 등록 메시지)을 받는다. 배경 창은 탐색기가 없애도 앱이 꺼지지 않게 MainWindow의 PostQuitMessage를 뺀다(diff). 시작 때 붙이기 실패는 예외(오류 창), 실행 중 실패는 5초마다 다시 시도
  - Claude가 한 것: resources/resource.h(IDR_TRAY_MENU, ID_TRAY_PAUSE, ID_TRAY_EXIT), app.rc(트레이 메뉴, `#pragma code_page(65001)`로 한글 메뉴) → rc 컴파일 확인
  - "diff 승인" → Claude가 Main.cpp·MainWindow.cpp에 적용 (초안과 동일)
  - 작성 완료 (2026-11-27): AppMessages.cpp 완전히 같음, 4파일은 주석 생략·띄어쓰기만. 코드 차이 2곳(SingleInstance.h:10 `()l`, App.h:19 `int Run;`) → "고쳐줘"로 Claude가 수정
  - Claude: CMake app 목록에 7파일. Visual Studio가 새 파일을 underlay_core·underlay_desktop·underlay_tests·underlay.exe에 따옴표 경로로 자동 추가해 둔 것을 걷어냄(core·tests에 들어가 `resource.h`를 못 찾음)
  - 빌드: 6개 .cpp 컴파일 경고 0, ctest 15/15 통과. underlay.exe 링크만 LNK1168로 실패 — 지난 F5의 underlay.exe(PID 34608, 부모 devenv.exe)가 디버거에 붙은 채 남아 있었음 → 사용자 요청으로 Claude가 Stop-Process → 다시 빌드 통과(경고 0), ctest 15/15. TYPING_LOG 7줄 기록
  - 사용자 F5 실행 4번(2026-11-27 17:49·17:50·17:56·17:58): 모두 `tray icon added` → `attached: layout RAISED`까지 기록, 종료 기록은 없음 (Shift+F5 등 강제 종료로 판단 — 소멸자가 안 돌아 로그·복구 없음)
  - Claude 직접 확인 (2026-11-30, 도구에서 실행 → 로그는 MSIX 가상화 사본에 남음):
    - [x] 30초 넘게 살아 있음(5초 자기 점검이 실패 없이 돎)
    - [x] 제어 창(UnderlayControlWindow)에 WM_COMMAND ID_TRAY_EXIT → `exit chosen from tray menu` → `detached, wallpaper re-applied` → `main window destroyed` → `exiting (code0)`
    - [x] 두 번째 실행 → `already running: notified the existing instance, exiting`(종료 코드 0), 기존 앱 `second instance was started`
  - 트레이 메뉴 문제 (2026-11-30, 진단 diff 3번 승인 → Claude 적용):
    - 아이콘이 숨겨진 아이콘 칸(`^`)에 들어감(Windows 11 기본, `IsPromoted` 비어 있음, 사용자가 꺼낼 수 없음)
    - 클릭은 버전 4로 정상 도착(0x7B WM_CONTEXTMENU, 0x400 NIN_SELECT). 메뉴는 떴지만 커서 바로 위에 떠서 `^` 칸과 겹침 → 그 칸이 마우스 클릭을 가로채 `command 0` (키보드 ↑ Enter로는 40002)
    - 고침: TrayIcon::ShowMenu가 `TPM_RETURNCMD`로 고른 ID를 받아 WM_COMMAND를 직접 보내고, `WindowFromPoint`+`GetAncestor(GA_ROOT)`로 커서 밑 창 영역을 `TPMPARAMS::rcExclude`에 넣어 `TPM_VERTICAL`로 비켜 띄움. `NIM_SETVERSION` 실패 경고, `tray callback`·`tray menu` 진단 로그 추가
    - [x] 11:23 마우스로 "종료" → `avoid (2245,1238)-(2479,1392)`(= `^` 칸), `command 40002` → `exit chosen` → `detached, wallpaper re-applied` → `exiting (code0)`
  - [x] 탐색기 재시작 (11:27): 5초 점검이 먼저 `self-check: parent changed` → 다시 붙임(새 Progman 0x203A0, `sent 0x052C`), 4초 뒤 `TaskbarCreated` → 트레이 다시 추가 + 한 번 더 붙임 → 마우스 "종료"로 정상 종료
  - 진단 로그 두 줄(`tray callback`, `tray menu`)을 debug로 낮춤 ("diff 승인" → Claude 적용) → 빌드 경고 0, ctest 15/15
  - **단위 5 완료** (2026-11-30). 남은 작은 확인: 두 번 실행 때 풍선이 화면에 보이는지(알림 도착은 로그로 확인)
- 알게 된 것: Visual Studio에서 "새 항목 추가"로 파일을 만들면 CMakeLists.txt의 여러 타깃에 자동으로 끼워 넣는다 → 작성 완료 때 CMake diff도 확인

- 단위 6 제시함 (2026-11-30): [20/20] spike/D3DSpike.cpp(110) — 붙인 창에 HWND용 플립 스왑체인, 10초 동안 분홍/청록 1초 교대로 Present 후 스스로 종료. Claude: CMake `UNDERLAY_BUILD_SPIKE` 옵션(기본 OFF, d3d11·dxgi는 SDK 기본 라이브러리) → 초안 컴파일·링크 경고 0
  - 작성 완료 (2026-11-30): 코드 차이 11곳(19 `uderlay`, 30·32~33 여분의 ThrowLastError와 `}`로 함수가 일찍 닫힘, 46·68 로그 문구, 50 `throwIfFailed`·`D3DD11`, 51 `nulltpr`, 58 `DXGI_USAGE_TARGET_OUTPUT`, 60 `desc/DXGI_SWAP_EFFECT`, 62 `&&swapChain`) → "고쳐줘"로 Claude가 수정
  - Claude: `-DUNDERLAY_BUILD_SPIKE=ON`으로 구성 → underlay_spike.exe 빌드 경고 0, ctest 15/15. TYPING_LOG 기록
  - 첫 실행은 Visual Studio 시작 항목이 underlay.exe라 본체가 떴음(스파이크 기록 없음) → 시작 항목 목록에 underlay_spike.exe가 안 보여 탐색기에서 실행
  - [x] 2026-11-30 13:51 스파이크: `swap chain ready (flip discard, hwnd), layout RAISED` → `presented 751 frames in 10000 ms` → `detached, wallpaper re-applied`, 사용자 눈 확인 "색이 바뀌었어" → ADR 004 작성 → **단위 6 완료**
- 단위 5 커밋 89c472f (2026-11-30)

## 다음 할 일
- Phase 4 실행 계획 내기 (docs/prompts/phase-4.md — Media Engine 영상 배경, WIC 이미지 배경, 채우기 방식)
- docs/spec/questions.md 의 남은 질문(Q4~Q6)에 답하기

## Phase 3 진행 기록
- Phase 3 실행 계획 제시함 (2026-12-02): 직접 칠 18파일, 단위 6개, 결정 5개(오버레이 방식·조절값 배정·배경 폴더 위치·의존성 nlohmann-json/imgui·테스트 기대값) — **승인, 추천안 모두** (2026-12-02): 1) 오류 오버레이는 Dear ImGui(DX11 백엔드만) 2) 조절값은 순서대로 빈틈없이 + 이름 매크로 자동 생성 3) Debug는 CMake가 FE/wallpapers 원본 경로를 넣고, 없으면 exe 옆 wallpapers\ 4) nlohmann-json(ordered_json)·imgui[dx11-binding] 추가 5) 테스트 기대값은 계획 그대로
- Phase 3 단위 1 제시함 (2026-12-02): library 7파일 — PropertyValue.h, Package.h, PackageJson.h, PropertyLayout.h, Package.cpp, PropertyParse.cpp, PropertyLayout.cpp. 계획에서 바뀐 점: Package.cpp가 170줄이 넘어 조절값 읽기·색 읽기를 PropertyParse.cpp로, json 타입을 library 안에서만 쓰는 PackageJson.h로 나눔 → 전체 18 → 20파일. 조절값 이름은 셰이더 매크로가 되므로 식별자 검사 추가
  - Claude: vcpkg.json에 nlohmann-json(3.12.0), CMake `underlay_library`(json은 PRIVATE), tests/PackageTest.cpp(11)·PropertyLayoutTest.cpp(4) → 초안 사본 컴파일 경고 0, 15/15 통과. 타이핑 대기
  - 작성 완료 (2026-12-02): 헤더 4개 차이 없음, Package.cpp·PropertyParse.cpp는 줄바꿈만. PropertyLayout.cpp 12줄 `SlotNeeded`(s 빠짐) + 41줄 `","`·45줄 `""`(문자열 안 공백 — Claude의 첫 대조가 공백 무시 비교라 놓쳤고 ctest MakesNamedMacros가 잡음) → "고쳐줘"로 Claude가 수정. CMake: Visual Studio가 여덟 곳에 끼워 넣은 줄 제거
  - 빌드 경고 0, **ctest 43/43** → **단위 1 완료** (바탕화면 변화 없음), 커밋 4e52d3d
- Phase 3 단위 2 제시함 (2026-12-02): [8/20] wallpaper/FrameInput.h(19), [9/20] wallpaper/FrameConstants.h(44) + VirtualScreen.h/.cpp diff(`Uv`, `CursorToMonitorUv`). 계획에서 바뀐 점: 상수 버퍼를 채우는 `MakeFrameConstants`를 ShaderWallpaper.cpp 대신 FrameConstants.h에 둠(순수 함수라 테스트로 바이트 위치까지 확인 가능). 대역·조절값은 `alignas(16) std::array<float, N>`로 둠(float4 배열과 같은 바이트)
  - Claude: tests/FrameConstantsTest.cpp(3), VirtualScreenTest에 커서 4개 → 초안·diff 사본 컴파일 경고 0, 14/14 통과. diff 승인·타이핑 대기
  - "diff 승인" → Claude가 VirtualScreen.h/.cpp에 적용 (확인한 사본과 동일). 빌드 경고 0, **ctest 47/47** (커서 4개 포함, FrameConstantsTest는 작성 완료 뒤 CMake 연결). 두 헤더 타이핑 대기
  - 작성 완료 (2026-12-02): FrameInput.h 코드 차이 없음(주석 생략). FrameConstants.h는 처음엔 저장 전이라 0바이트 → 저장 후 24줄 `kPropertyFloat`(s 빠짐), 4줄 `<wallpaper/FrameInput.h>` → `"..."` → "고쳐줘"로 Claude가 수정. CMake: Visual Studio가 아홉 곳에 끼워 넣은 줄 제거, wallpaper 헤더를 underlay_render 목록에, FrameConstantsTest 등록
  - 빌드 경고 0, **ctest 50/50** → **단위 2 완료** (바탕화면 변화 없음), 커밋 cc30b5e
- Phase 3 단위 3 제시함 (2026-12-02): [10/20] render/ShaderCompiler.h(27), [11/20] wallpaper/IWallpaper.h(43), [12/20] wallpaper/ShaderWallpaper.h(40), [13/20] render/ShaderCompiler.cpp(75), [14/20] wallpaper/ShaderWallpaper.cpp(110) + diff 5파일(FullscreenPass.h/.cpp: 정점 셰이더와 그리기만, RenderCommand.h: AddTarget이 모니터 사각형을 받음·LoadWallpaper·ReloadWallpaper, RenderThread.cpp: 모니터마다 IWallpaper·커서·일시정지 동안 시간 멈춤, App.cpp: AddTarget 한 줄). Claude: shaders/prelude.hlsli, test_pattern_ps.hlsl을 프렐류드 규약으로(+커서 고리), CMake(작성 완료 뒤)
  - 계획에서 바뀐 점: `IWallpaper::Load`가 패키지 폴더를 따로 받음(Package에는 폴더가 없어서), `Error()` 추가(단위 6 오버레이용), App.cpp diff가 단위 4보다 먼저 한 줄. 테스트 패턴의 모니터별 위상(iMonitor)은 새 cbuffer에 없어서 뺌
  - 사본 확인: 앱 전체 컴파일·rc·링크 경고 0. D3DCompile 프로브: 정상 컴파일, 세미콜론 빠짐 → `main.hlsl(11,5-9): error X3000`(#line으로 패키지 파일 기준 줄 번호). 발견: UTF-8 BOM이 붙은 파일은 "Illegal character"로 실패 → ReadTextFile에서 BOM 제거, 프로브로 확인
  - 작성 완료 (2026-12-03): 두 .cpp는 코드 차이 없음(줄바꿈만). ShaderCompiler.h 3줄 `<wrl.client.h>`, IWallpaper.h 15줄 멤버 이름 `device` 빠짐, IWallpaper 안에 ShaderWallpaper의 override·private 멤버가 들어가고 순수 가상 함수가 빠짐(ShaderWallpaper.h에는 private 부분이 없음) → "고쳐줘"로 Claude가 수정
  - "diff 승인" → Claude가 diff 5파일(확인한 사본과 동일), shaders/prelude.hlsli·test_pattern_ps.hlsl, CMake 적용(underlay_library를 render 앞으로, render가 library·monitor를 PUBLIC 링크 — RenderCommand.h가 Package·Rect를 노출해서 계획의 PRIVATE에서 바꿈, 셰이더 복사에 *.hlsli, FrameConstantsTest 조건을 순수 헤더 두 개로). Visual Studio가 끼워 넣은 줄은 이번엔 없음
  - 빌드 경고 0, **ctest 50/50**. F5 수동 확인 통과 (2026-12-03): 같은 테스트 패턴 + 커서 모니터에만 흰 고리, 일시정지 뒤 물결이 이어짐, 로그 `render: wallpaper 'test pattern' loaded`, D3D 누수 보고 없음 → **단위 3 완료**, 커밋 948ffa6
- Phase 3 단위 4 제시함 (2026-12-03): [15/20] library/PackageLoader.h(25), [16/20] library/PackageLoader.cpp(74) + diff 7파일(Paths.h/.cpp: `WallpaperDir()`, RenderThread.h/.cpp: 시작 배경을 `optional<LoadWallpaper>`로 받음, App.h/.cpp/AppMessages.cpp: 패키지 목록·"다음 배경")
  - 계획에서 바뀐 점: 시작 배경을 RenderThread 생성자로 넘김(명령으로 보내면 첫 프레임에 테스트 패턴이 잠깐 보이고 셰이더를 두 번 컴파일해서). library가 폴더 이름 변환에 core(StringConvert)를 링크. 건너뛴 패키지의 로그는 library가 아니라 App이 남김(library는 spdlog를 모름)
  - Claude: FE/wallpapers 샘플 3개(aurora·noise-flow·ring-visualizer: project.json, main.hlsl, preview.jpg), docs/adr/006-shader-package-convention.md, 승인 뒤 적용할 resource.h·app.rc("다음 배경" 40003)·CMake(Debug에 `UNDERLAY_DEV_WALLPAPER_DIR`, PackageLoader를 library에, library→core 링크, PackageLoaderTest 등록)
  - 사본 확인: 앱 전체 컴파일·rc·링크 경고 0. tests/PackageLoaderTest.cpp(4) 사본 통과. preview.jpg는 scratchpad 도구가 진짜 PackageLoader + ShaderWallpaper로 화면 밖에 그려 WIC로 저장 → 세 샘플 모두 컴파일·그림 확인
  - "diff 승인" (2026-12-04) → Claude가 diff 7파일(확인한 사본과 동일), resource.h·app.rc, CMake, tests/PackageLoaderTest.cpp 적용. 두 파일이 없어 library·render·앱이 건너뛰어짐(타이핑 모드) → 빌드 경고 0, ctest 35/35(library 테스트 15개 잠시 빠짐). 두 파일 타이핑 대기
  - 작성 완료 (2026-12-04): PackageLoader.cpp 코드 차이 없음. PackageLoader.h 11줄 `LoadRepost` → 미리 받은 허락("고칠 필요 있으면 해줘")으로 Claude가 `LoadReport`로 수정
  - 빌드 경고 0, **ctest 54/54** (PackageLoader 4개 포함). F5 수동 확인 통과 (2026-12-04, 사용자 눈 확인): 두 모니터에 aurora, 트레이 "다음 배경"으로 noise-flow → ring-visualizer → aurora 순환 → **단위 4 완료**
    - 참고: Claude 도구에서 보이는 underlay.log는 12-02 10:41에서 멈춰 있어 오늘 실행 로그 줄은 대조하지 못함(로그 위치 확인은 백로그)
  - 커밋 b705494 (2026-12-04)
- Phase 3 단위 5 제시함 (2026-12-04): [17/20] core/FileWatcher.h(31), [18/20] core/FileWatcher.cpp(68) + diff 3파일(App.h/.cpp: 지금 패키지 폴더 감시, "다음 배경" 때 감시 폴더 바꾸기, AppMessages.cpp: 알림 → 200ms 타이머 → ReloadWallpaper 명령)
  - 감시는 지금 보여 주는 패키지 폴더 하나(하위 폴더 포함). 다시 컴파일만 함 — project.json을 고친 것은 재시작해야 반영(백로그 후보)
  - 사본 확인: 앱 전체 컴파일·링크 경고 0. tests/FileWatcherTest.cpp(4: 파일 쓰기 → 메시지, 조용하면 0개, 소멸자 500ms 안에 끝남, 없는 폴더는 예외) 사본 통과
  - 작성 완료 (2026-12-07): 두 파일 코드 차이 없음(줄바꿈·주석만). Claude가 CMake(core에 FileWatcher, FileWatcherTest 등록)와 tests/FileWatcherTest.cpp 적용 → 빌드 경고 0
  - 발견: 파일 쓰기 테스트가 10번에 1~2번 실패 — 감시 스레드가 ReadDirectoryChangesW를 걸기 전의 변경은 놓친다(생성 직후 몇 ms). 앱에서는 문제없어 테스트에 100ms 기다림을 넣음 → 30번 반복 실패 0, **ctest 58/58**
  - "diff 승인" (2026-12-07) → Claude가 App.h/.cpp/AppMessages.cpp 적용(확인한 사본과 동일). 첫 빌드에서 `underlay_core.lib` LNK1235(기호 테이블 손상 — 빌드 두 개가 겹친 것으로 보임) → lib 지우고 다시 빌드 → 경고 0, **ctest 58/58**. F5 수동 확인 통과 (2026-12-07, 사용자 확인): main.hlsl 저장 → 바로 반영, 오타 → 이전 화면 유지, 고치면 다시 반영, "다음 배경" 뒤 감시 폴더 바뀜. 시험으로 고친 셰이더는 원래대로 → **단위 5 완료**, 커밋 0ced8cb
- Phase 3 단위 6 제시함 (2026-12-07): [19/20] render/DebugOverlay.h(25), [20/20] render/DebugOverlay.cpp(61) + RenderThread.cpp diff(오버레이를 장치 뒤에 만들고, 주 모니터에만 배경 위에 덧그림)
  - Claude: vcpkg.json에 `imgui[dx11-binding]`(계획에서 승인됨, 설치된 버전 1.93.0, 정적 라이브러리). 작성 완료 뒤 CMake(`find_package(imgui)`, render 목록에 DebugOverlay, render가 `imgui::imgui` PRIVATE 링크)
  - 결정: 오류 상자는 **오른쪽 위**(아이콘이 왼쪽 위부터 채워지고 오버레이보다 위에 그려져서), 내장 벡터 글꼴 20px(영문·숫자만 — 한글 제목은 깨짐, 백로그), 오류가 없으면 ImGui 프레임을 아예 건너뜀
  - 사본 확인: 앱 전체 컴파일·링크 경고 0. 화면 밖 프로브(진짜 ShaderWallpaper + DebugOverlay, D3D 디버그 레이어): aurora → 세미콜론 뺀 사본 불러오기 실패 → 이전 화면 유지 + 오른쪽 위에 `main.hlsl(6,5): error X3000` 상자 확인
  - 작성 완료 (2026-12-08): DebugOverlay.h 코드 차이 없음(주석 생략, Draw 선언 한 줄). DebugOverlay.cpp 3줄 `imhui_impl_dx11.h`, 18·49줄 `ImGui_ImplDx11_`(대소문자), 38줄 `SetNextWindowSize` 중복으로 `SetNextWindowBgAlpha` 빠짐 → "고쳐줘"로 Claude가 수정. Claude가 CMake 적용(`find_package(imgui)`, render 목록, `imgui::imgui` PRIVATE) → 빌드 경고 0, ctest 58/58
  - "diff 승인" (2026-12-08) → Claude가 RenderThread.cpp 적용(확인한 사본과 동일) → 빌드 경고 0, **ctest 58/58**. F5 수동 확인 통과 (2026-12-08, 사용자 확인): main.hlsl 오타 저장 → 주 모니터 오른쪽 위 오류 상자 + 이전 화면 유지, 고치고 저장 → 상자 사라지고 바로 반영 → **단위 6 완료**

## Phase 2 진행 기록
- Phase 2 실행 계획 **승인** (2026-11-30): 직접 칠 19파일, 단위 8개. 결정 5개 모두 추천안 — 1) 트레이 "일시정지" 켬(단위 5) 2) MonitorWindow가 넘겨받으면 MainWindow 삭제(직전에 다시 확인) 3) 박자 방식은 실행 인자 `--pacing=vsync|primary|timer` 4) 기본 어댑터 + 로그 5) 테스트 기대값은 계획의 경우·숫자 그대로
- Phase 2 단위 1 제시함 (2026-11-30): [1/19] core/CommandQueue.h(74). Claude: tests/CommandQueueTest.cpp(6개) → 초안과 함께 미리 돌려 6/6 통과, 경고 0. CMake 연결은 작성 완료 후
- 사용자 요청 "하나씩 말고 여러 개" → 단위 2·3을 함께 제시 (2026-11-30): [2/19] monitor/MonitorInfo.h(29), [3/19] VirtualScreen.h(28), [4/19] VirtualScreen.cpp(53), [5/19] MonitorManager.h(22), [6/19] MonitorManager.cpp(69) + Main.cpp diff(시작 때 모니터 로그). Claude: tests/VirtualScreenTest.cpp(7개) → 초안으로 7/7 통과, 경고 0. 초안 프로브 결과: 모니터 2대, 가상 화면 (-2560,0)-(2560,1440), 둘 다 dpi 96, id는 `\\?\DISPLAY#SAM716E...`(주)·`SAM716D`(왼쪽) 인터페이스 경로
  - "diff 승인" → Claude가 Main.cpp에 적용
  - 작성 완료 (2026-11-30): CommandQueue.h·MonitorInfo.h·VirtualScreen.h·MonitorManager.h 코드 차이 없음. VirtualScreen.cpp 6곳(6 `)` 빠짐, 16 `;`, 17 `''`, 27 `)`, 33 `strtold`·34~37 `_Pre_unknown_` — IntelliSense), MonitorManager.cpp 로그 문구 2곳 → "고쳐줘"로 Claude가 수정
  - Claude: CMake — Visual Studio가 다섯 타깃에 끼워 넣은 줄 제거, core 목록에 CommandQueue.h, `underlay_monitor` 라이브러리(Shcore), 앱이 underlay_monitor 링크, 테스트 2개 추가 → 빌드 경고 0, **ctest 28/28** (Smoke 3, StringConvert 7, CommandQueue 6, LayoutDetector 5, VirtualScreen 7). TYPING_LOG 6줄
  - [x] F5 (15:44): `monitors: 2, virtual screen (-2560,0)-(2560,1440)` + 주(`SAM716E`, (0,0)-(2560,1440))·왼쪽(`SAM716D`, (-2560,0)-(0,1440)) 둘 다 dpi 96 → **단위 1~3 완료**, 커밋 a7e8e72
- Phase 2 단위 4 제시함 (2026-11-30): [7/19] monitor/MonitorWindow.h(24), [8/19] MonitorWindow.cpp(38) + diff 7파일(DesktopHost.h/.cpp/Check.cpp: 모니터 사각형을 받고 Z 순서 점검을 "아이콘 뷰 아래~WorkerW 위"로, App.h/.cpp/AppMessages.cpp: 모니터마다 창+DesktopHost, Main.cpp: 단위 3 진단 줄 제거). 초안+diff를 scratchpad 사본에서 컴파일·rc·링크 경고 0
  - "diff 승인" → Claude가 7파일에 적용, 컴파일 확인한 사본과 동일 (MonitorWindow 두 파일 타이핑 대기)
  - 작성 완료 (2026-11-30): MonitorWindow.h 차이 없음, MonitorWindow.cpp 3줄 `ThrowIfFalied.h` + 문구 3곳 → "고쳐줘"로 Claude가 수정. CMake: Visual Studio가 여섯 타깃에 끼워 넣은 줄 제거, underlay_monitor 목록에 두 파일
  - 빌드: underlay.exe·underlay_tests 경고 0, ctest 28/28. **underlay_spike만 실패** — D3DSpike.cpp가 옛 `DesktopHost(HWND)` 생성자를 씀(로컬 캐시에 스파이크 옵션이 켜져 있어서 빌드됨, CI는 꺼져 있음) → "diff 승인" → Claude가 42줄을 주 모니터 사각형(`0,0,SM_CXSCREEN,SM_CYSCREEN`)으로 수정 → 전체 빌드 경고 0, ctest 28/28
  - [x] F5 (16:35): 모니터 창 2개 `[primary] (0,0)-(2560,1440)`·`(-2560,0)-(0,1440)` 둘 다 `attached: layout RAISED, parent 0x203A0`, 사용자 눈 확인 "둘 다 검정". 약 30초(점검 6번) 동안 self-check 실패 없음, 트레이 종료 → `detached, wallpaper re-applied` 2번 → `exiting (code0)` → **단위 4 완료**
  - 결정 2: 사용자 "지우고 커밋해" → MainWindow.h/.cpp 삭제(git 기록에 남음, 예: `git show 518ab6e:BE/src/app/MainWindow.cpp`), CMake 앱 목록·Msimg32 링크 정리 → 빌드 경고 0, ctest 28/28. 커밋 c9dec58
- Phase 2 단위 5 제시함 (2026-11-30): [9/19] render/Device.h(24), [10/19] Device.cpp(60), [11/19] SwapTarget.h(25), [12/19] SwapTarget.cpp(45), [13/19] RenderCommand.h(27), [14/19] RenderThread.h(28), [15/19] RenderThread.cpp(116) + diff 5파일(App.h/.cpp/AppMessages.cpp: 렌더 스레드 시작·정지·일시정지, TrayIcon.h/.cpp: 일시정지 체크 표시). Claude가 할 것: app.rc "일시정지" 켜기, CMake underlay_render(d3d11·dxgi)
  - 초안 사본 컴파일·rc·링크 경고 0. Claude 도구에서 7초 시험 실행: `device created with debug layer`, `adapter Intel(R) UHD Graphics 750`, `thread started, 2 targets`, `59.5 fps`, 종료 시 `thread stopped` → 배경 복구 2번 → code0 (교착 없음)
  - "diff 승인" → Claude가 5파일 + app.rc("일시정지" 켬) 적용, 시험한 사본과 동일 (render 7파일 타이핑 대기)
  - 작성 완료 (2026-12-01): Device.h/.cpp·SwapTarget.h/.cpp·RenderThread.h 차이 없음. RenderCommand.h 14줄 `ReOpenFile`(자동 완성), RenderThread.cpp 19줄 `-.5`·23줄 `1.of`·45줄 `Clock::now)`·52줄 `std:Loptional … nextafter`·96줄 문구 → "고쳐줘"로 Claude가 수정. CMake: Visual Studio가 여섯 타깃에 끼워 넣은 줄 제거, underlay_render(PUBLIC core, PRIVATE d3d11·dxgi) 추가, 앱이 underlay_render 링크
  - 빌드 경고 0, ctest 28/28. F5 수동 확인 대기
  - [x] F5 (2026-12-01 11:43): 두 모니터 attached RAISED, `device created with debug layer`, `adapter Intel(R) UHD Graphics 750`, `thread started, 2 targets`, `59.9`·`60.1 fps`, 사용자 눈 확인. Shift+F5로 꺼서 일시정지·트레이 종료·누수 보고는 아직 → 다시 확인
  - [x] F5 2번째 (11:45): 트레이 명령 40001 → `pause chosen` → `render: paused`(16ms), 다시 40001 → `resume chosen` → `render: resumed`. 이번에도 Shift+F5로 끔
  - [x] 종료 경로 (11:46, Claude가 직접 실행 + traypoke exit): `exit chosen from tray menu` → `render: thread stopped`(2ms) → `detached, wallpaper re-applied` 2번 → `exiting (code0)`, 종료 코드 0. 교착 없음
  - [x] D3D 누수 보고(VS 출력 창, 트레이 종료): Live 객체는 ID3D11Device 하나뿐(보고하는 장치 자신) → 누수 없음 → **단위 5 완료** (2026-12-01), 커밋 d0596dd
- Phase 2 단위 6 제시함 (2026-12-01): [16/19] core/Paths.h(17), [17/19] Paths.cpp(46), [18/19] render/FullscreenPass.h(28), [19/19] FullscreenPass.cpp(94) + diff 3파일(SwapTarget.h/.cpp: 크기·RTV 접근자, RenderThread.cpp: 단색 대신 FullscreenPass로 그리기). 계획에서 바뀐 점: Paths에 `HideUserProfile` 추가(셰이더 컴파일 오류 문구에 사용자 폴더 경로가 들어가서, CLAUDE.md 로그 규칙)
  - Claude: BE/shaders/fullscreen_vs.hlsl·test_pattern_ps.hlsl(가장자리 1px 흰 테두리 + 오른쪽 위 128×32 1px 체크 무늬 = 배율 선명도 확인용), CMake `underlay_shaders` 타깃(빌드마다 exe 옆 shaders\로 copy_if_different), underlay_render에 d3dcompiler 링크 → 현재 트리 빌드 경고 0
  - 초안 사본: fxc 엄격 모드 경고 0, cl/link 경고 0. 시험 실행 3가지 — 정상(`shaders compiled`, 59.8 fps, code0), 깨진 셰이더(`thread failed: compile test_pattern_ps.hlsl failed` + `%USERPROFILE%\...(1,36-38): error X3004`, 앱은 살아 있고 code0), 파일 없음(HRESULT 0x80070002, code0)
  - "diff 승인" → Claude가 SwapTarget.h/.cpp·RenderThread.cpp 적용, 시험한 사본과 동일 (Paths·FullscreenPass 4파일 타이핑 대기)
  - 작성 완료 (2026-12-01): Paths.cpp·FullscreenPass.h/.cpp 차이 없음(토큰 단위 비교). Paths.h 5줄 `namespace {` → "고쳐줘"로 Claude가 `namespace underlay::core {`로 수정. CMake: Visual Studio가 일곱 곳(셰이더 복사 타깃 포함)에 끼워 넣은 줄 제거, core 목록에 Paths, render 목록에 FullscreenPass
  - 빌드 경고 0, ctest 28/28
  - [x] F5 (16:18): `render: shaders compiled` → `thread started, 2 targets` → 첫 5초 51.2 fps(시작 구간 포함) 뒤 59.5~60.1 fps 유지, 사용자 눈 확인(물결 패턴·테두리·체크 무늬) → **단위 6 완료**, 커밋 2cb8b65
- Phase 2 단위 7 제시함 (2026-12-01): 새 파일 없음, diff 3파일(App.h/.cpp/AppMessages.cpp). WM_DISPLAYCHANGE·WM_DPICHANGED·WM_SETTINGCHANGE → 1초 디바운스 타이머(kDisplayTimer) → `OnDisplaySettled`가 MonitorManager::Refresh로 목록을 비교해 바뀐 경우에만 Reattach(배경 복구가 보내는 WM_SETTINGCHANGE로 되풀이되지 않게)
  - 사본 시험: 경고 0. 시작 때 Windows가 보낸 0x7E·0x1A 3개 → 1초 뒤 `display settled: monitors unchanged` 한 번. traypoke로 WM_DISPLAYCHANGE 3번(0.2초 간격) → 마지막 것 1초 뒤 한 번만 확인, 다시 붙이지 않음. 종료 code0. 실제 변경(끊기·배율)은 사용자 수동 확인
  - "diff 승인" → Claude가 3파일 적용, 시험한 사본과 동일 → 빌드 경고 0, ctest 28/28. 수동 확인 대기: 보조 모니터 끊기/연결, 주 모니터 배율 150%(체크 무늬 선명도), 다시 붙인 뒤 D3D Live 객체
  - 첫 시도는 앱을 켜기 전에 설정을 바꿔서 기록 없음(정상). 2026-12-01 17:08: 사용자가 지금은 보조 모니터를 끌 수 없음 → **끊기/연결 확인은 미룸 (Phase 2 완료 조건이라 완료 보고 전에 다시)**, 배율 확인부터
  - 배율 150% (17:07~09, 사용자 "글자·아이콘 커졌어"): 로그에 알림이 **하나도 없음**(fps도 그대로). Claude가 시험용 WM_SETTINGCHANGE("UnderlayTest") 브로드캐스트 → 즉시 받고 1초 뒤 `monitors unchanged` → 받는 길은 정상. 결론: **배율만 바꾸면 숨은 제어 창에는 WM_DPICHANGED·WM_SETTINGCHANGE·WM_DISPLAYCHANGE가 오지 않는다**. 화면은 물리 픽셀 그대로라 깨지거나 흐려지지는 않음
  - 보강안: 5초 점검 타이머에서도 모니터 목록을 비교(`OnDisplaySettled` → `bool ReattachIfMonitorsChanged()`로 바꿔 두 타이머가 같이 씀). 사본 빌드 경고 0. diff 승인 대기
  - "diff 승인" → Claude가 3파일 적용(사본과 동일). 켜져 있던 17:05 실행은 traypoke exit로 정상 종료(code0) → 빌드 경고 0, ctest 28/28. 13초 실행: 5초 점검 2번 동안 다시 붙이지 않음, code0. 배율 150% 재확인 대기
  - [x] 배율 재확인 (17:21 F5): 150% → 17:22:23 5초 점검이 `monitors changed: 0 added, 0 removed, 1 changed` → 다시 붙이기 1.6초 → 주 모니터 `dpi 144`, `thread started, 2 targets`. 100% → 17:22:37 같은 경로로 `dpi 96`. 다시 붙인 뒤 첫 5초 54~56 fps, 그다음 59 fps대. 끝에 종료 로그 없음(Shift+F5로 보임)
  - [x] 렌더 스레드 재시작 2번(17:22:23·37) 때 VS 출력 창 D3D Live 보고: 모두 ID3D11Device 하나뿐 → 누수 없음 → **단위 7 완료** (보조 모니터 끊기/연결만 미룸 — Phase 2 완료 보고 전에), 커밋 a0de0c7
- Phase 2 단위 8 제시함 (2026-12-01): 새 파일 없음, diff 6파일 — RenderCommand.h(`enum class Pacing` + ToString, AddTarget에 `primary`), RenderThread.h/.cpp(박자 방식 받기, Present(1/0) 선택, timer일 때만 sleep, fps 로그에 프로세스 CPU% 추가 `GetProcessTimes`), App.h/.cpp(pacing 전달, 주 모니터 표시), Main.cpp(`--pacing=` 읽기)
  - 사본 빌드 경고 0. Claude가 방식마다 27초 측정: timer 평균 59.0fps·cpu 6.1%, vsync 59.6·6.8%, primary 59.7·9.4% (코어 하나 기준, Debug). 모니터: 주 DISPLAY5 75Hz, 왼쪽 DISPLAY6 59Hz, 둘 다 Intel UHD 750 → 한 루프가 가장 느린 모니터에 끌려가 셋 다 60
  - Claude: docs/adr/005-frame-pacing.md 초안(제안: timer 기본, vsync/primary는 진단용). diff·ADR 결정 승인 대기
  - "diff 승인, timer 확정" → Claude가 6파일 적용(사본과 동일), ADR 005 상태 확정 → 빌드 경고 0, ctest 28/28. F5 확인 대기(`frame pacing: timer`, `fps, cpu %`)
  - [x] F5 확인 (2026-12-02 10:33, VS): `frame pacing: timer` → RAISED 두 모니터 붙음 → `thread started, 2 targets, pacing timer` → 59.6~60.2 fps, cpu 4.1~9.4% (6개 평균 약 6.9%, 측정값 6.1%와 비슷). 끝에 종료 로그 없음(Shift+F5로 보임 — 트레이 종료 경로는 단위 5·7에서 확인함) → **단위 8 완료**, 커밋 b7a13ca
  - 보조 모니터 끊기/연결 재시도 (2026-12-02 10:40): 그 사이 앱이 꺼져 있어 기록 없음(마지막 로그 10:34:21). 사용자 "못 끊어, 다음 단계로" → 확인 못 한 채 Phase 2 완료

## 막힌 것
- (없음)

## 백로그
- 핫 리로드가 project.json 변경(제목·조절값)은 반영하지 않음 — 지금은 재시작해야 함. 패키지를 다시 읽어 LoadWallpaper로 보내기
- FileWatcher: 생성 직후 감시를 걸기 전 몇 ms의 변경은 놓침. 첫 ReadDirectoryChangesW를 생성자에서 걸면 없앨 수 있음
- 모니터마다 같은 셰이더를 따로 컴파일함 (2대면 두 번). 컴파일 결과(바이트코드)를 한 번 만들어 나눠 쓰기
- ShaderCompiler의 ReadTextFile BOM 제거를 테스트로 고정하기
- 앱 로그 위치 확인: 2026-12-04 F5 실행 뒤에도 Claude 도구에서 보이는 underlay.log가 12-02 10:41에서 멈춰 있음
- Main.cpp: 로그 문구 `(code{})` 띄어쓰기 (동작 영향 없음. `GetMessage` → `GetMessageW`는 단위 5에서 루프가 App::Run으로 옮겨 가며 해결)
- 탐색기 재시작 때 5초 점검과 TaskbarCreated가 둘 다 Reattach해서 두 번 붙이고 배경도 두 번 다시 적용함 (동작 문제 없음. 이미 건강하면 TaskbarCreated에서는 트레이만 다시 추가하도록)
- MainWindow::WndProc도 App처럼 콜백 경계에서 예외를 잡아 로그하기, 쓰이지 않게 된 MainWindow::Show 정리
- 스파이크 옵션이 Visual Studio 시작 항목에 안 보임 (명령줄 캐시에만 켜져 있음). 필요하면 CMakePresets에 스파이크용 프리셋 추가
- 크래시 때 처리되지 않은 예외 필터로 바탕화면 복구 + 다음 실행 때 한 번 더 정리 (03-desktop 표, Phase 1 범위 밖)
- **보조 모니터 뽑기/꽂기 자동 복구 수동 확인** (Phase 2 완료 조건 중 못 한 것). 기대: `monitors changed: 0 added, 1 removed` → `thread started, 1 targets`, 다시 꽂으면 `1 added` → `2 targets`
- D3D 장치 잃음(DXGI_ERROR_DEVICE_REMOVED/RESET) 처리 — Present 실패 때 장치부터 다시 만들기
- 모니터별 박자(대기 가능 스왑체인 또는 모니터별 렌더 스레드) — ADR 005의 다시 검토할 조건
- Release 빌드에서 CPU% 다시 재기 (ADR 005 측정은 Debug + 디버그 레이어)
- Main.cpp `ParsePacing`은 순수 로직인데 테스트가 없음 — 설정이 들어오는 Phase에서 옮기며 테스트

- 오류 오버레이 글꼴이 영문·숫자만 — 한글 패키지 제목이 깨짐. 맑은 고딕을 필요한 글자만 넣어 쓰기(시작 시간 확인)