// 엔진 기본 배경 (패키지가 하나도 없을 때): 시간에 따라 색이 흐르는 물결 + 확인용 표시 세 가지
// - 화면 가장자리 1픽셀 흰 테두리: 창이 모니터에 꼭 맞게 붙었는지
// - 오른쪽 위 128×32 픽셀 체크 무늬: 배율(100%/150%)에서 흐릿하게 늘어나지 않는지 (선명하면 잔 격자로 보인다)
// - 커서 둘레의 흰 고리: iMouse가 이 모니터 기준으로 맞게 들어오는지 (커서가 있는 모니터에만 보인다)
// cbuffer·PsIn·CenteredUv는 엔진이 앞에 붙이는 prelude.hlsli에 있다

float4 main(PsIn i) : SV_Target {
    float2 p = CenteredUv(i.uv);
    float t = iTime * 0.5;

    float wave = sin(p.x * 3.0 + t) + sin(p.y * 4.0 - t * 1.3) + sin(length(p) * 6.0 - t * 2.0);
    float3 color = 0.5 + 0.5 * cos(wave + t + float3(0.0, 2.1, 4.2));

    float2 px = i.position.xy;
    float2 cursorPx = iMouse.xy * iResolution;
    if (abs(length(px - cursorPx) - 40.0) < 2.0) {
        color = 1.0;
    }
    if (px.x < 1.0 || px.y < 1.0 || px.x > iResolution.x - 1.0 || px.y > iResolution.y - 1.0) {
        color = 1.0;
    }
    if (px.x > iResolution.x - 129.0 && px.y < 33.0 && px.y > 1.0) {
        color = ((uint(px.x) + uint(px.y)) & 1u) ? 1.0 : 0.0;
    }
    return float4(color, 1.0);
}
