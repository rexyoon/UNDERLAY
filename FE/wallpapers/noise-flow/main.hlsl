// Noise Flow — 천천히 흐르는 잉크 무늬 (UNDERLAY 샘플). 노이즈로 좌표를 두 번 비트는 "도메인 왜곡"
// 조절값 매크로: scale(무늬 크기), colorA(어두운 쪽), colorB(밝은 쪽). 커서 근처가 살짝 밝아진다

float Hash(float2 p) {
    p = frac(p * float2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return frac(p.x * p.y);
}

float Noise(float2 p) {
    float2 cell = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(Hash(cell), Hash(cell + float2(1.0, 0.0)), u.x),
                lerp(Hash(cell + float2(0.0, 1.0)), Hash(cell + float2(1.0, 1.0)), u.x), u.y);
}

// 크기를 반씩 줄인 노이즈 다섯 겹 (겹마다 좌표를 돌려서 격자 무늬가 안 보이게)
float Fbm(float2 p) {
    float sum = 0.0;
    float amplitude = 0.5;
    for (int octave = 0; octave < 5; ++octave) {
        sum += amplitude * Noise(p);
        p = mul(float2x2(1.6, 1.2, -1.2, 1.6), p);
        amplitude *= 0.5;
    }
    return sum;
}

float4 main(PsIn i) : SV_Target {
    float2 uv = CenteredUv(i.uv);
    float2 p = uv * scale;
    float t = iTime * 0.08;

    float2 q = float2(Fbm(p + float2(0.0, t)), Fbm(p + float2(5.2, 1.3 - t)));
    float2 r = float2(Fbm(p + 3.0 * q + float2(1.7, 9.2) + t * 1.5), Fbm(p + 3.0 * q + float2(8.3, 2.8) - t));
    float f = Fbm(p + 3.0 * r);

    float3 color = lerp(colorA.rgb, colorB.rgb, saturate(f * f * 2.2));
    color = lerp(color, float3(0.95, 0.9, 0.8), saturate(length(q) * 0.6 - 0.35));
    color *= 0.55 + 0.6 * f;

    // 커서가 이 모니터에 있으면 그 둘레가 은은하게 밝아진다 (다른 모니터면 멀어서 0에 가깝다)
    float glow = exp(-length(uv - CenteredUv(iMouse.xy)) * 4.0);
    color += colorB.rgb * glow * 0.15;
    return float4(color, 1.0);
}
