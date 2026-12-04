# ADR 006 — 셰이더 패키지 규약: 프렐류드 자동 삽입, 진입 함수 main, 조절값 이름 매크로

- 상태: 확정 (2026-12-03, Phase 3 단위 3·4. 결정 2·3은 Phase 3 실행 계획 승인 때 추천안으로 정함)

## 맥락
셰이더 배경은 `FE/wallpapers/<이름>/` 폴더 하나(패키지)다. `project.json`이 종류·진입 파일·조절값을 적고,
진입 파일(`main.hlsl`)은 엔진이 실행 중에 `D3DCompile`로 컴파일한다(Phase 3).
패키지를 쓰는 사람(지금은 나, 나중엔 다른 사람)이 매번 cbuffer 배치, 정점 셰이더 출력 모양, 조절값이 몇 번 칸인지를
알아야 한다면 실수가 쉽고, 엔진이 cbuffer를 바꿀 때 모든 패키지가 깨진다. 그래서 "엔진이 무엇을 주고, 패키지는 무엇만 쓰는가"를 정한다.

## 선택지

| 항목 | 선택지 A (채택) | 선택지 B |
|---|---|---|
| 공통 선언 | 엔진이 `prelude.hlsli`를 소스 앞에 **자동으로** 붙인다 | 패키지가 `#include "underlay.hlsli"`를 직접 쓴다 (include 처리기 필요) |
| 진입 함수 | 이름 `main` 고정: `float4 main(PsIn i) : SV_Target` | project.json에 진입 함수 이름 |
| 조절값 | 순서대로 빈틈없이 `iProps` 16칸에 배정 + 엔진이 **이름 매크로** 생성 | 색을 float4 경계에 맞춰 칸을 비우고, 셰이더가 `iProps[n]`을 직접 쓴다 |
| 개발 중 배경 폴더 | Debug는 CMake가 넣은 `FE/wallpapers` 원본 경로, 없으면 exe 옆 `wallpapers\` | exe 옆으로 복사 / 실행 인자 `--wallpapers=` |

## 결정

### 1. 컴파일할 소스를 엔진이 이어 붙인다
```
<BE/shaders/prelude.hlsli>
<조절값 이름 매크로>          예: #define speed iProps[0].x
                                   #define tint float4(iProps[0].y, iProps[0].z, iProps[0].w, iProps[1].x)
#line 1 "main.hlsl"
<패키지의 main.hlsl>
```
- 프렐류드가 주는 것: `cbuffer Frame`(`iTimeRes`, `iMouse`, `iBands[16]`, `iProps[4]` — C++ `FrameConstants`와 바이트까지 같다),
  `iTime`·`iResolution`·`iBass` 매크로, `struct PsIn { float4 position : SV_Position; float2 uv : TEXCOORD0; }`,
  `Band(i)`(대역 0~63), `CenteredUv(uv)`(세로 -1~1, 가로는 화면 비율만큼).
- `#line 1 "main.hlsl"` 덕분에 오류 문구의 줄 번호가 패키지 파일 기준이다: `main.hlsl(11,5-9): error X3000: ...`.
- include 처리기를 넘기지 않는다 → 패키지 안의 `#include`는 컴파일 오류다. 패키지는 파일 하나로 끝난다.
- 파일 맨 앞의 UTF-8 BOM은 엔진이 떼고 컴파일한다(D3DCompile은 BOM을 "Illegal character"로 거부한다. 2026-12-02 프로브로 확인).

### 2. 진입 함수는 `float4 main(PsIn i) : SV_Target`, 대상 `ps_5_0`
정점 셰이더는 엔진의 화면 전체 삼각형(`fullscreen_vs.hlsl`) 하나다. 패키지는 픽셀 셰이더만 쓴다.

### 3. 조절값: 적힌 순서대로 빈틈없이, 이름으로 쓴다
- 슬라이더 1칸, 색 4칸(RGBA). 합이 16칸을 넘는 패키지는 읽을 때 거부한다.
- 색은 언제나 `float4`로 펼쳐진다(`tint.rgb`처럼 쓴다). 칸이 float4 경계에 맞으면 `iProps[n]` 그대로, 아니면 `float4(...)`로 모은다.
- 조절값 이름은 그대로 매크로 이름이 되므로 C 식별자(영문·숫자·밑줄, 숫자로 시작하지 않음)만 받는다.

### 4. 실패해도 화면은 꺼지지 않는다
읽기·컴파일이 실패하면 이전 셰이더로 계속 그리고, 오류 문구를 로그로 남긴다(단위 6에서 화면 오버레이에도 띄운다).
처음부터 한 번도 성공하지 못했으면 검정으로 지운다. 패키지가 하나도 없으면 엔진 기본 배경(`test_pattern_ps.hlsl`, 같은 규약)이 뜬다.

### 5. 배경 폴더 찾기 (`core::WallpaperDir()`)
- Debug 빌드: CMake가 `UNDERLAY_DEV_WALLPAPER_DIR`로 `FE/wallpapers`의 절대 경로를 넣는다. 그 폴더가 있으면 그것을 쓴다
  → 원본 `main.hlsl`을 고치면 복사 없이 바로 엔진이 본다(단위 5 핫 리로드의 전제).
- 그 밖에는 exe 옆 `wallpapers\`. 로그에는 사용자 폴더를 `%USERPROFILE%`로 줄여 남긴다.
- 바로 아래 폴더를 **이름순**으로 훑는다. 그 순서가 트레이 "다음 배경"의 순서다. 잘못된 패키지는 이유를 로그에 남기고 건너뛴다.
  Phase 3은 `shader` 종류만 띄우고, video·image·web은 "not supported yet"으로 건너뛴다.

## 결과와 트레이드오프
- 패키지 셰이더가 짧고 읽기 쉽다(샘플 3개 모두 50줄 안팎). cbuffer를 바꿔도 프렐류드만 고치면 된다 — 단, 매크로·함수 이름(`iTime`, `Band` 등)은 공개 약속이 되어 바꾸기 어렵다.
- 패키지는 프렐류드와 같은 이름(`iTime`, `PsIn`, `Band`, `CenteredUv`)을 직접 선언하면 안 된다(재정의 오류).
- 공통 함수를 여러 파일로 나눌 수 없다(include 없음). 셰이더 하나짜리 배경에는 충분하다.
- 조절값을 빈틈없이 넣으니 색이 float4 경계를 넘으면 `float4(...)`로 모으는 비용이 조금 있다(무시할 만함).
- Release·설치본은 exe 옆 `wallpapers\`를 보므로, 샘플을 그쪽으로 옮기는 일은 설치 Phase에서 한다.

## 다시 검토할 조건
- 여러 패스(이전 프레임 버퍼, 텍스처 입력)가 필요한 배경이 생길 때 → project.json에 패스 목록, 프렐류드에 텍스처 슬롯
- 패키지가 공통 함수 라이브러리를 원할 때 → 엔진이 정한 폴더만 여는 include 처리기
- 조절값이 16칸을 넘는 요구가 나올 때 → cbuffer의 `iProps`를 늘리고 ADR 갱신(FrameConstants 크기도 바뀐다)
