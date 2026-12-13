typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);

struct D2Block128Strc { __m128 v[8]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block128Strc tCapture; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014175E738[];   // 0x000000014175E738

// 0x000000014097C010
D2FunctorStrc* sub_000000014097C010(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    for (int i = 0; i < 8; ++i)
        _mm_storeu_ps(pDest->tCapture.v[i].m128_f32, pThis->tCapture.v[i]);
    pDest->pVTable = g_000000014175E738;
    return pDest;
}
