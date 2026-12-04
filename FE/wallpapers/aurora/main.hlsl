// Aurora — 밤하늘에 흔들리는 오로라 커튼 (UNDERLAY 샘플, 오디오 없이도 움직인다)
// 프렐류드(엔진이 앞에 붙임)가 iTime, iResolution, PsIn, CenteredUv와 조절값 매크로 speed, tint를 준다

float Hash(float2 p) {
    p = frac(p * float2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return frac(p.x * p.y);
}

// 값 노이즈: 격자 네 귀퉁이의 난수를 부드럽게 섞는다
float Noise(float2 p) {
    float2 cell = floor(p);
    float2 f = frac(p);
    float2 u = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(Hash(cell), Hash(cell + float2(1.0, 0.0)), u.x),
                lerp(Hash(cell + float2(0.0, 1.0)), Hash(cell + float2(1.0, 1.0)), u.x), u.y);
}

float4 main(PsIn i) : SV_Target {
    float2 p = CenteredUv(i.uv);
    p.y = -p.y;  // 위쪽이 +y
    float t = iTime * speed;

    // 하늘: 지평선은 남색, 위로 갈수록 검정
    float3 color = lerp(float3(0.02, 0.04, 0.10), float3(0.0, 0.0, 0.02), saturate(p.y * 0.5 + 0.5));

    // 별: 3픽셀 칸마다 드물게 하나, 천천히 반짝인다
    float2 starCell = floor(i.position.xy / 3.0);
    float star = step(0.997, Hash(starCell));
    float twinkle = 0.5 + 0.5 * sin(t * 2.0 + Hash(starCell + 7.0) * 6.28);
    color += star * twinkle * 0.8 * saturate(p.y + 0.6);

    // 오로라 커튼 세 겹: 아랫단이 물결치고, 위로 갈수록 옅어지며, 세로 줄무늬가 흐른다
    for (int layer = 0; layer < 3; ++layer) {
        float k = (float)layer;
        float x = p.x * (0.8 + k * 0.35) + k * 1.7;
        float wave = sin(x * 1.3 + t * 0.4 + k) * 0.25 + Noise(float2(x * 1.5, t * 0.15 + k)) * 0.35;
        float edge = p.y - (0.1 + k * 0.12 + wave);  // 커튼 아랫단에서 위로 잰 거리
        float curtain = exp(-max(edge, 0.0) * (3.0 + k)) * smoothstep(-0.02, 0.05, edge);
        float rays = 0.6 + 0.4 * Noise(float2(x * 12.0, t * 0.6 + k * 3.0));
        float3 layerColor = lerp(tint.rgb, float3(0.55, 0.25, 0.85), saturate(edge * 1.2 + k * 0.15));
        color += layerColor * curtain * rays * (0.55 - k * 0.12);
    }
    return float4(color, 1.0);
}
