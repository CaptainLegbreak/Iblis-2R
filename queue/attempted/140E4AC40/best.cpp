#include <emmintrin.h>

extern const __m128 g_00000001415E6770;   // 0x00000001415E6770
extern const __m128 g_00000001415E67B0;   // 0x00000001415E67B0
extern const __m128 g_00000001415E6C40;   // 0x00000001415E6C40
extern const __m128 g_00000001415E6C30;   // 0x00000001415E6C30
extern const __m128 g_0000000141738E30;   // 0x0000000141738E30
void sub_0000000140E4FA70(float* pDst, const float* pSrc, unsigned int nCount);   // 0x0000000140E4FA70

static __forceinline __m128 Exp2(__m128 v, __m128 vNegOne)
{
    const __m128 cBounds = g_00000001415E6770;
    const __m128 vHi = _mm_shuffle_ps(cBounds, cBounds, 0x55);
    const __m128 vLo = _mm_shuffle_ps(cBounds, cBounds, 0x00);
    const __m128i vBias = _mm_castps_si128(_mm_shuffle_ps(cBounds, cBounds, 0xAA));
    v = _mm_min_ps(v, vHi);
    v = _mm_max_ps(v, vLo);
    __m128 n = _mm_add_ps(v, g_00000001415E6C30);
    n = _mm_sub_ps(n, g_00000001415E6C40);
    n = _mm_add_ps(n, g_00000001415E6C30);
    const __m128 m = _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(v, n), vNegOne), n);
    const __m128 f = _mm_sub_ps(v, m);
    const __m128i i = _mm_add_epi32(_mm_cvttps_epi32(m), vBias);
    const __m128 scale = _mm_castsi128_ps(_mm_slli_epi32(i, 23));
    const __m128 c = g_00000001415E67B0;
    __m128 p = _mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c, c, 0xFF), f), _mm_shuffle_ps(c, c, 0xAA)), _mm_mul_ps(f, f)),
                          _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c, c, 0x55), f), _mm_shuffle_ps(c, c, 0x00)));
    return _mm_mul_ps(p, scale);
}

// The power-of-two of each component of a stream of 4-float vectors, each side with its own byte stride.
// 0x0000000140E4B040
void sub_0000000140E4B040(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    if (nDstStride == sizeof(float) * 4)
        sub_0000000140E4FA70(pDst, pSrc, nCount * 4);
    else
    {
        const float* pEnd = (const float*)((const char*)pDst + nCount * nDstStride);
        if (pDst >= pEnd)
            return;
        const __m128 vNegOne = g_0000000141738E30;
        for (; pDst < pEnd; pSrc = (const float*)((const char*)pSrc + nSrcStride), pDst = (float*)((char*)pDst + nDstStride))
        {
            for (unsigned int i = 0; i < 4; ++i)
                _mm_store_ss(&pDst[i], Exp2(_mm_set1_ps(pSrc[i]), vNegOne));
        }
    }
}
