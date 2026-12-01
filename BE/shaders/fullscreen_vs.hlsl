// 정점 버퍼 없이 화면 전체를 덮는 큰 삼각형 하나 (C++에서 Draw(3, 0)으로 그린다)
// SV_VertexID 0, 1, 2 → 클립 좌표 (-1, 1) (3, 1) (-1, -3)
// 화면(-1~1 사각형)을 다 덮고, 밖으로 나간 부분은 GPU가 잘라 낸다
// 사각형 두 개(삼각형 2개) 대신 하나를 쓰면 대각선 이음매가 없다

struct VsOut {
    float4 position : SV_Position;
    float2 uv : TEXCOORD0;  // 화면 왼쪽 위 (0, 0) ~ 오른쪽 아래 (1, 1)
};

VsOut main(uint id : SV_VertexID) {
    VsOut o;
    o.uv = float2((id << 1) & 2, id & 2);  // (0,0) (2,0) (0,2)
    o.position = float4(o.uv * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    return o;
}
