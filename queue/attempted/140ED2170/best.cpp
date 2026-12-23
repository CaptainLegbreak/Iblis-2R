#include <immintrin.h>

// 0x7FFFFFFF four times
extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60

extern float g_0000000142068548;   // 0x0000000142068548

// Twelve floats, moved as one value.
struct Block3
{
    __m128 v[3];
};

static __forceinline __m128 Value(__m128 v)
{
    return _mm_sqrt_ps(_mm_and_ps(v, g_00000001416CEA60));
}

// The square roots of the absolute values of nCount floats; the last ones, one by one, are x times the fast reciprocal root.
// 0x0000000140ED2170
void sub_0000000140ED2170(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 15) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 r[4];
            r[0] = Value(_mm_load_ps(pSrc));
            r[1] = Value(_mm_load_ps(pSrc + 4));
            r[2] = Value(_mm_load_ps(pSrc + 8));
            r[3] = Value(_mm_load_ps(pSrc + 12));
            _mm_store_ps(pDst, r[0]);
            *(Block3*)(pDst + 4) = *(const Block3*)&r[1];
            pSrc += 16;
            pDst += 16;
        }
    }
    {
        const float* pEnd4 = pEnd - 4;
        while (pDst <= pEnd4)
        {
            _mm_storeu_ps(pDst, Value(_mm_loadu_ps(pSrc)));
            pSrc += 4;
            pDst += 4;
        }
    }
    const __m128 tZero = _mm_setzero_ps();
    while (pDst < pEnd)
    {
        __m128 x = _mm_load_ss(pSrc);
        ++pSrc;
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
        __m128 r = _mm_rsqrt_ss(x);
        r = _mm_add_ss(r, _mm_and_ps(_mm_cmp_ps(_mm_load_ss(&g_0000000142068548), x, _CMP_EQ_OQ), x));
        _mm_store_ss(pDst++, _mm_and_ps(_mm_mul_ss(r, x), _mm_cmp_ps(tZero, x, _CMP_NEQ_UQ)));
    }
}
