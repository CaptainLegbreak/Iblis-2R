// Absolute values of nCount floats, packed: sixteen at a time and four at a time where both sides are aligned to 16
// bytes, then one at a time.
#include <emmintrin.h>
extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60

static __forceinline __m128 Abs(__m128 x)
{
    return _mm_and_ps(x, g_00000001416CEA60);
}

// 0x0000000140ED43C0
void sub_0000000140ED43C0(float* pDst, const float* pSrc, unsigned int nCount)
{
    float* pEnd16 = pDst + nCount;
    float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pDst | (unsigned char)(unsigned long long)pSrc) & 0xF) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 a[4];
            a[0] = Abs(_mm_loadu_ps(pSrc));
            a[1] = Abs(_mm_loadu_ps(pSrc + 4));
            a[2] = Abs(_mm_loadu_ps(pSrc + 8));
            a[3] = Abs(_mm_loadu_ps(pSrc + 12));
            _mm_storeu_ps(pDst, a[0]);
            _mm_storeu_ps(pDst + 4, a[1]);
            _mm_storeu_ps(pDst + 8, a[2]);
            _mm_storeu_ps(pDst + 12, a[3]);
            pSrc += 16;
            pDst += 16;
        }
    }
    while (pDst <= pEnd - 4)
    {
        _mm_storeu_ps(pDst, Abs(_mm_loadu_ps(pSrc)));
        pSrc += 4;
        pDst += 4;
    }
    while (pDst < pEnd)
    {
        const __m128 x = _mm_load_ss(pSrc++);
        _mm_store_ss(pDst++, _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1)));
    }
}
