// Builds a right-handed off-centre orthographic projection matrix (Direct3D's OrthoOffCenterRH layout: depth
// mapped to 0..1, translation in the last row).
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

struct Matrix4_140B51EF0
{
    __m128 r[4];
};

static __forceinline __m128 MakeVector_140B51EF0(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}

// 0x0000000140B51EF0
Matrix4_140B51EF0 sub_0000000140B51EF0(float fLeft, float fRight, float fBottom, float fTop, float fNear, float fFar)
{
    Matrix4_140B51EF0 m;
    m.r[0] = MakeVector_140B51EF0(2.0f / (fRight - fLeft), 0.0f, 0.0f, 0.0f);
    m.r[1] = MakeVector_140B51EF0(0.0f, 2.0f / (fTop - fBottom), 0.0f, 0.0f);
    m.r[2] = MakeVector_140B51EF0(0.0f, 0.0f, 1.0f / (fNear - fFar), 0.0f);
    m.r[3] = MakeVector_140B51EF0(-(fLeft + fRight) / (fRight - fLeft), -(fBottom + fTop) / (fTop - fBottom), fNear / (fNear - fFar), 1.0f);
    return m;
}
