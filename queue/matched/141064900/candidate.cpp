typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_set_ps1(float f);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

extern float g_0000000142068548;   // 0x0000000142068548
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Bounds_141064900
{
    float aMin[4];        // 0x00
    float aMax[4];        // 0x10
    float fScale;         // 0x20
    float fOffset;        // 0x24
    void* pOwner;         // 0x28
    int aIds[4];          // 0x30
};

// 0x0000000141064900
Bounds_141064900* sub_0000000141064900(Bounds_141064900* pBounds)
{
    _mm_storeu_ps(pBounds->aMin, _mm_set_ps1(g_0000000142068548));
    _mm_storeu_ps(pBounds->aMax, _mm_set_ps1(g_0000000142068548));
    pBounds->pOwner = 0;
    pBounds->fScale = 1.0f;
    pBounds->fOffset = 0.0f;
    const int nId = g_0000000141D38140;
    pBounds->aIds[0] = nId;
    pBounds->aIds[1] = nId;
    pBounds->aIds[2] = nId;
    pBounds->aIds[3] = nId;
    return pBounds;
}
