// Cube root of the absolute value of each float in an array, vectorised four at a time.
#include <emmintrin.h>

extern __m128 g_00000001415E6BF0;    // 0x00000001415E6BF0
extern __m128 g_00000001415E6C70;    // 0x00000001415E6C70
extern float g_0000000141F78F58;           // 0x0000000141F78F58

static inline __m128 CbrtAbs4(__m128 tValue)
{
    const __m128 x = _mm_and_ps(tValue, g_00000001415E6BF0);
    const __m128i tEstimate = _mm_mulhi_epu16(_mm_set1_epi32(0xAAABAAAB), _mm_castps_si128(x));
    const __m128 tIsSpecial = _mm_cmpeq_ps(_mm_and_ps(x, g_00000001415E6C70), g_00000001415E6C70);
    const __m128 tMask = _mm_or_ps(_mm_cmpeq_ps(_mm_setzero_ps(), x), tIsSpecial);
    const __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(tEstimate, 1), _mm_set1_epi32(0x2A508935)));
    const __m128 tReciprocal = _mm_rcp_ps(_mm_mul_ps(y, y));
    const __m128 tSpecial = _mm_and_ps(g_00000001415E6C70, tIsSpecial);
    const __m128 r = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(tReciprocal, x), _mm_add_ps(y, y)), _mm_set1_ps(0.33333334f));
    return _mm_or_ps(_mm_andnot_ps(tMask, r), tSpecial);
}

// 0x0000000140E4E8A0
void sub_0000000140E4E8A0(float* pDst, const float* pSrc, unsigned int nCount)
{
    float* pEnd = pDst + nCount;

    if ((((unsigned char)(size_t)pSrc | (unsigned char)(size_t)pDst) & 0xF) == 0)
    {
        while (pDst <= pEnd - 16)
        {
            __m128 aResult[4];
            for (int i = 0; i < 4; ++i)
                aResult[i] = CbrtAbs4(_mm_loadu_ps(pSrc + i * 4));
            pSrc += 16;
            for (int i = 0; i < 4; ++i)
                _mm_storeu_ps(pDst + i * 4, aResult[i]);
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
        const __m128i tEstimate = _mm_mulhi_epu16(_mm_set1_epi32(0xAAABAAAB), _mm_castps_si128(_mm_shuffle_ps(x, x, 0)));
        const __m128 tInf = _mm_set_ss(g_0000000141F78F58);
        const __m128 tIsSpecial = _mm_cmpeq_ss(_mm_and_ps(x, tInf), tInf);
        const __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(tEstimate, 1), _mm_set1_epi32(0x2A508935)));
        __m128 r = _mm_mul_ss(_mm_rcp_ss(_mm_mul_ss(y, y)), x);
        const __m128 tMask = _mm_or_ps(_mm_cmpeq_ss(x, _mm_setzero_ps()), tIsSpecial);
        const __m128 tSpecial = _mm_and_ps(tIsSpecial, g_00000001415E6C70);
        r = _mm_mul_ss(_mm_add_ss(r, _mm_add_ss(y, y)), _mm_set_ss(0.33333334f));
        r = _mm_and_ps(r, _mm_xor_ps(tMask, _mm_castsi128_ps(_mm_set1_epi32(-1))));
        _mm_store_ss(pDst++, _mm_or_ps(r, tSpecial));
    }
}
