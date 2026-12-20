// Cube root of the absolute value of each float in an array, two refinement steps, vectorised four at a time.
#include <emmintrin.h>

extern __m128 g_00000001416CEA60;    // 0x00000001416CEA60
extern __m128 g_00000001416CEA90;    // 0x00000001416CEA90
extern const __m128 g_0000000141824E80;    // 0x0000000141824E80
extern float g_0000000142068548;           // 0x0000000142068548

static inline __m128 CbrtAbs4(__m128 tValue)
{
    const __m128 x = _mm_and_ps(tValue, g_00000001416CEA60);
    __m128i tEstimate = _mm_mulhi_epu16(_mm_castps_si128(x), _mm_set1_epi32(0xAAABAAAB));
    const __m128 tIsSpecial = _mm_cmpeq_ps(_mm_and_ps(x, g_00000001416CEA90), g_00000001416CEA90);
    const __m128 tMask = _mm_or_ps(_mm_cmpeq_ps(x, _mm_setzero_ps()), tIsSpecial);
    __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(tEstimate, 1), _mm_set1_epi32(0x2A508935)));
    for (unsigned int nSteps = 2; nSteps != 0; --nSteps)
    {
        const __m128 tSquare = _mm_mul_ps(y, y);
        const __m128 tTwice = _mm_add_ps(y, y);
        __m128 tReciprocal = _mm_rcp_ps(tSquare);
        const __m128 tError = _mm_mul_ps(_mm_mul_ps(tSquare, tReciprocal), tReciprocal);
        tReciprocal = _mm_sub_ps(_mm_add_ps(tReciprocal, tReciprocal), tError);
        y = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(tReciprocal, x), tTwice), g_0000000141824E80);
    }
    return _mm_or_ps(_mm_andnot_ps(tMask, y), _mm_and_ps(tIsSpecial, g_00000001416CEA90));
}

// 0x0000000140ED2700
void sub_0000000140ED2700(float* pDst, const float* pSrc, unsigned int nCount)
{
    float* pEnd = pDst + nCount;

    if ((((unsigned char)(size_t)pDst | (unsigned char)(size_t)pSrc) & 0xF) == 0)
    {
        while (pDst <= pEnd - 16)
        {
            const __m128 r0 = CbrtAbs4(_mm_loadu_ps(pSrc));
            const __m128 r1 = CbrtAbs4(_mm_loadu_ps(pSrc + 4));
            const __m128 r2 = CbrtAbs4(_mm_loadu_ps(pSrc + 8));
            const __m128 r3 = CbrtAbs4(_mm_loadu_ps(pSrc + 12));
            pSrc += 16;
            _mm_storeu_ps(pDst, r0);
            _mm_storeu_ps(pDst + 4, r1);
            _mm_storeu_ps(pDst + 8, r2);
            _mm_storeu_ps(pDst + 12, r3);
            pDst += 16;
        }
    }

    while (pDst <= pEnd - 4)
    {
        const __m128 r = CbrtAbs4(_mm_loadu_ps(pSrc));
        pSrc += 4;
        _mm_storeu_ps(pDst, r);
        pDst += 4;
    }

    while (pDst < pEnd)
    {
        __m128 x = _mm_load_ss(pSrc++);
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
        const __m128 tInf = _mm_set_ss(g_0000000142068548);
        const __m128i tEstimate = _mm_mulhi_epu16(_mm_castps_si128(_mm_shuffle_ps(x, x, 0)), _mm_set1_epi32(0xAAABAAAB));
        const __m128 tIsSpecial = _mm_cmpeq_ss(_mm_and_ps(x, tInf), tInf);
        const __m128 tMask = _mm_or_ps(_mm_cmpeq_ss(x, _mm_setzero_ps()), tIsSpecial);
        __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(tEstimate, 1), _mm_set1_epi32(0x2A508935)));
        for (int i = 0; i < 2; ++i)
        {
            const __m128 tSquare = _mm_mul_ss(y, y);
            __m128 tReciprocal = _mm_rcp_ss(tSquare);
            tReciprocal = _mm_sub_ss(_mm_add_ss(tReciprocal, tReciprocal), _mm_mul_ss(_mm_mul_ss(tSquare, tReciprocal), tReciprocal));
            y = _mm_mul_ss(_mm_add_ss(_mm_mul_ss(tReciprocal, x), _mm_add_ss(y, y)), _mm_set_ss(0.33333334f));
        }
        const __m128 tSpecial = _mm_and_ps(tIsSpecial, g_00000001416CEA90);
        y = _mm_and_ps(_mm_xor_ps(tMask, _mm_castsi128_ps(_mm_set1_epi32(-1))), y);
        _mm_store_ss(pDst++, _mm_or_ps(y, tSpecial));
    }
}
