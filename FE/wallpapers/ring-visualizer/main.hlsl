// Ring Visualizer — 소리에 맞춰 뛰는 고리 (UNDERLAY 샘플). 오디오 값이 0이면 천천히 숨 쉬듯 움직인다
// 조절값 매크로: ringColor, sensitivity. 오디오: iBass(저음 에너지), Band(i)(64개 대역) — Phase 3에서는 모두 0

static const float kPi = 3.14159265;

float4 main(PsIn i) : SV_Target {
    float2 p = CenteredUv(i.uv);
    float r = length(p);
    float angle = atan2(p.y, p.x);  // -pi ~ pi

    float breathe = 0.5 + 0.5 * sin(iTime * 0.8);  // 소리가 없을 때의 숨
    float energy = saturate(iBass * sensitivity);
    float radius = 0.45 + 0.03 * breathe + 0.12 * energy;

    // 고리 바깥의 막대 64개: 대역 값이 작으면 느린 물결이 대신 높이를 정한다
    float slot = (angle / (2.0 * kPi) + 0.5) * 64.0;  // 0 ~ 64
    int band = min((int)slot, 63);
    float idle = 0.04 + 0.03 * sin(iTime * 1.5 + (float)band * 0.4);
    float height = max(Band(band) * sensitivity * 0.3, idle);
    float gap = step(abs(frac(slot) - 0.5), 0.32);  // 막대 사이 틈
    float bar = gap * step(radius + 0.02, r) * step(r, radius + 0.02 + height);

    float ring = smoothstep(0.012, 0.0, abs(r - radius));
    float glow = exp(-abs(r - radius) * 14.0) * (0.35 + 0.4 * energy + 0.15 * breathe);

    float3 background = float3(0.02, 0.025, 0.04) * (1.2 - r * 0.6);
    float3 color = background + ringColor.rgb * (ring + glow + bar * 0.8);
    return float4(color, 1.0);
}
