union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);

extern "C" double fabs(double);
#pragma intrinsic(fabs)

// 0x00000001400C7050
static __declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}

struct Float4_140F48C20
{
    float x, y, z, w;
};

struct Pair_140F48C20
{
    Float4_140F48C20 tValue;                // 0x00
    Float4_140F48C20 tAbs;                  // 0x10
};

// Stores the vector and its component-wise absolute value, and returns pOut.
// 0x0000000140F48C20
Pair_140F48C20* sub_0000000140F48C20(Pair_140F48C20* pOut, const Float4_140F48C20* pIn)
{
    __m128 v = _mm_loadu_ps(&pIn->x);
    __m128 a;
    a.m128_f32[0] = sub_00000001400C7050(v.m128_f32[0]);
    a.m128_f32[1] = sub_00000001400C7050(v.m128_f32[1]);
    a.m128_f32[2] = sub_00000001400C7050(v.m128_f32[2]);
    a.m128_f32[3] = sub_00000001400C7050(v.m128_f32[3]);
    _mm_storeu_ps(&pOut->tValue.x, v);
    _mm_storeu_ps(&pOut->tAbs.x, a);
    return pOut;
}
