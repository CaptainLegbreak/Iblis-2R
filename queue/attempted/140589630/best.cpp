union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned __int64 m128_u64[2];
    __int8 m128_i8[16];
    __int16 m128_i16[8];
    __int32 m128_i32[4];
    __int64 m128_i64[2];
    unsigned __int8 m128_u8[16];
    unsigned __int16 m128_u16[8];
    unsigned __int32 m128_u32[4];
};

extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_div_ps(__m128 a, __m128 b);

extern const __m128 g_0000000141575480;   // 0x0000000141575480

struct Vec2_140589630
{
    float x;
    float y;
};

static inline __m128 Load_140589630(float x, float y)
{
    __m128 v;
    v.m128_u64[1] = 0;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    return v;
}

struct Surface_140589630
{
    char aPad00[0x58];
    unsigned int nWidth;                    // 0x58
    unsigned int nHeight;                   // 0x5C
};

struct View_140589630
{
    Surface_140589630* pSurface;            // 0x00
    char aPad08[0x0C];
    unsigned int nLeft;                     // 0x14
    unsigned int nTop;                      // 0x18
    char aPad1C[4];
    unsigned int nRight;                    // 0x20
    unsigned int nBottom;                   // 0x24
};

// 0x0000000140589630
Vec2_140589630 sub_0000000140589630(const View_140589630* pView, Vec2_140589630 tPoint, bool bInset)
{
    float fLeftInset = 0.0f;
    float fTopInset = 0.0f;
    float fFarInset = 0.0f;
    if (bInset)
    {
        fLeftInset = 0.99f;
        fTopInset = 0.49f;
        fFarInset = 1.99f;
    }
    const __m128 tPoint4 = Load_140589630(tPoint.x, tPoint.y);
    const __m128 tSize = Load_140589630((float)pView->pSurface->nWidth, (float)pView->pSurface->nHeight);
    const __m128 tFar = Load_140589630((float)pView->nRight - fFarInset, (float)pView->nBottom - fFarInset);
    const __m128 tNear = Load_140589630((float)pView->nLeft + fLeftInset, (float)pView->nTop + fTopInset);
    const __m128 tResult = _mm_add_ps(_mm_mul_ps(_mm_div_ps(_mm_add_ps(tFar, tNear), tSize), tPoint4),
        _mm_mul_ps(_mm_sub_ps(g_0000000141575480, tPoint4), _mm_div_ps(tNear, tSize)));
    Vec2_140589630 tOut;
    tOut.x = tResult.m128_f32[0];
    tOut.y = tResult.m128_f32[1];
    return tOut;
}
