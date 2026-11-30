# ADR 004 — 바탕화면 창의 화면 출력: HWND용 플립 스왑체인 (DirectComposition 안 씀)

- 상태: 확정 (2026-11-30, Phase 1 검증 스파이크)

## 맥락
Phase 2부터 배경은 GDI 대신 Direct3D 11로 그린다(ADR 001). 우리 창은 바탕화면 아이콘 아래, Progman의 자식으로 붙는다(Phase 1 DesktopHost).
이 PC의 RAISED 구조에서 Progman에는 `WS_EX_NOREDIRECTIONBITMAP`이 붙어 있어서(ex `0x00200080`), 그 자식 창에 만든 스왑체인이
화면 합성기(DWM)에 합성되지 않을 위험이 있었다. 안 되면 DirectComposition(비주얼 트리에 스왑체인을 붙이는 방식)으로 가야 한다.

## 선택지

| 기준 | HWND용 스왑체인 (`CreateSwapChainForHwnd`, 플립 모델) | DirectComposition (`CreateSwapChainForComposition` + 비주얼) |
|---|---|---|
| 코드 양 | 적다 — 창 핸들 하나로 끝 | 많다 — DComp 장치·타깃·비주얼, Commit 관리 |
| 크기 바꾸기 | `ResizeBuffers` | `ResizeBuffers` + 비주얼 갱신 |
| 투명도·겹치기 | 창 전체가 불투명 | 프리멀티플라이드 알파로 겹치기 가능 |
| RAISED에서 동작 | 스파이크로 확인할 대상 | 스파이크 실패 시 대안 |
| 배우는 것 | D3D11·DXGI 기본 | DComp까지 (COM 인터페이스 더 많음) |

## 스파이크 (BE/src/spike/D3DSpike.cpp, CMake `UNDERLAY_BUILD_SPIKE`)
- 방법: DesktopHost로 붙인 빈 창(`DefWindowProcW`)에 `DXGI_SWAP_EFFECT_FLIP_DISCARD`, `B8G8R8A8_UNORM`, 버퍼 2개 스왑체인을 만들고,
  10초 동안 분홍/청록을 1초마다 번갈아 `ClearRenderTargetView` → `Present(1, 0)`.
- 환경: Windows 11 IoT Enterprise LTSC 2024 (26100), 2560×1440 두 대(주 모니터 오른쪽), 구조 RAISED, Progman `0x203A0`,
  GPU Intel UHD 750 + NVIDIA RTX 2060 (기본 어댑터 — 어느 쪽이 쓰였는지는 기록하지 않음).
- 결과 (2026-11-30 13:51):
  - 로그: `attached: layout RAISED` → `swap chain ready (flip discard, hwnd)` → `presented 751 frames in 10000 ms`(≈75fps, VSync 맞춤) → `detached, wallpaper re-applied`
  - 눈 확인: 주 모니터 아이콘 뒤 색이 1초마다 바뀜 (사용자 확인), 끝난 뒤 원래 배경으로 돌아옴

## 결정
HWND용 플립 스왑체인(`CreateSwapChainForHwnd` + `DXGI_SWAP_EFFECT_FLIP_DISCARD`)을 쓴다. DirectComposition은 쓰지 않는다.
Phase 2의 "모니터별 스왑체인"은 모니터마다 붙인 창 하나 + 이 방식의 스왑체인 하나로 만든다.

## 결과와 트레이드오프
- 렌더 코드가 단순하다. DComp 장치·비주얼 트리를 관리하지 않는다.
- 창 전체가 불투명하게 칠해진다. 배경 앱이라 문제없지만, 나중에 반투명 겹치기가 필요하면 DComp를 다시 본다.
- 확인한 것은 RAISED 한 가지다. CLASSIC(WorkerW) 구조에서는 아직 시험하지 않았다(이 PC에 없음).

## 다시 검토할 조건
- CLASSIC 구조의 PC나 다른 Windows 빌드에서 스왑체인 화면이 보이지 않을 때
- 여러 모니터·DPI가 다른 모니터에서 플립 모델이 깨질 때 (Phase 2에서 확인)
- 투명도나 웹 배경(WebView2)과 같은 창에서 겹쳐 그려야 할 때 (Phase 7)
