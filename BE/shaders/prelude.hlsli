// UNDERLAY 셰이더 프렐류드 — 엔진이 모든 배경 셰이더 앞에 자동으로 붙인다 (ADR 006)
// 패키지 셰이더는 이 파일을 #include하지 않는다. 붙이는 순서:
//   1) 이 파일  2) 조절값 이름 매크로 (#define sensitivity iProps[0].x ...)  3) #line 1 "main.hlsl"  4) 패키지 소스
// 진입 함수: float4 main(PsIn i) : SV_Target

// C++ wallpaper/FrameConstants.h와 바이트까지 같은 배치 (352바이트, 모두 float4라 빈틈이 없다)
cbuffer Frame : register(b0) {
    float4 iTimeRes;    // x: 시간(초) y: 너비 z: 높이 w: 저음 에너지(0~1)
    float4 iMouse;      // xy: 커서 위치(0~1, 이 모니터 기준, 다른 모니터에 있으면 0~1 밖) zw: 예비
    float4 iBands[16];  // 64개 주파수 대역(0~1), float4 하나에 4개씩
    float4 iProps[4];   // project.json의 조절값 (float 16칸, 색은 4칸씩 차지)
};

#define iTime iTimeRes.x
#define iResolution iTimeRes.yz
#define iBass iTimeRes.w

// fullscreen_vs.hlsl의 출력
struct PsIn {
    float4 position : SV_Position;  // 픽셀 좌표 (픽셀 중심이라 0.5, 1.5, ...)
    float2 uv : TEXCOORD0;          // 화면 왼쪽 위 (0, 0) ~ 오른쪽 아래 (1, 1)
};

// 대역 i(0~63)의 값
float Band(int i) {
    return iBands[i >> 2][i & 3];
}

// 세로 -1~1, 가로는 화면 비율만큼 늘린 좌표 (원이 찌그러지지 않는다)
float2 CenteredUv(float2 uv) {
    return (uv * 2.0 - 1.0) * float2(iResolution.x / iResolution.y, 1.0);
}
