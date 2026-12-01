// Phase 2 테스트 패턴: 시간에 따라 색이 흐르는 물결 + 확인용 표시 두 가지
// - 화면 가장자리 1픽셀 흰 테두리: 창이 모니터에 꼭 맞게 붙었는지
// - 오른쪽 위 128×32 픽셀 체크 무늬: 배율(100%/150%)에서 흐릿하게 늘어나지 않는지 (선명하면 회색 대신 잔 격자로 보인다)

// C++ FullscreenPass.cpp의 FrameConstants와 같은 순서·크기 (16바이트)
cbuffer Frame : register(b0) {
    float iTime;         // 시작 후 흐른 초
    float2 iResolution;  // 화면 픽셀 크기 (너비, 높이)
    float iMonitor;      // 모니터 번호 0, 1, ...
};

struct PsIn {
    float4 position : SV_Position;  // 픽셀 좌표 (픽셀 중심이라 0.5, 1.5, ...)
    float2 uv : TEXCOORD0;
};

float4 main(PsIn i) : SV_Target {
    // 세로 -1~1, 가로는 화면 비율만큼 늘린 좌표 (원이 찌그러지지 않게)
    float2 p = (i.uv * 2.0 - 1.0) * float2(iResolution.x / iResolution.y, 1.0);
    float t = iTime * 0.5 + iMonitor * 2.0;  // 모니터마다 위상을 달리한다

    float wave = sin(p.x * 3.0 + t) + sin(p.y * 4.0 - t * 1.3) + sin(length(p) * 6.0 - t * 2.0);
    float3 color = 0.5 + 0.5 * cos(wave + t + float3(0.0, 2.1, 4.2));

    float2 px = i.position.xy;
    if (px.x < 1.0 || px.y < 1.0 || px.x > iResolution.x - 1.0 || px.y > iResolution.y - 1.0) {
        color = 1.0;
    }
    if (px.x > iResolution.x - 129.0 && px.y < 33.0 && px.y > 1.0) {
        color = ((uint(px.x) + uint(px.y)) & 1u) ? 1.0 : 0.0;
    }
    return float4(color, 1.0);
}
