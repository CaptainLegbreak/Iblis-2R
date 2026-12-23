#include <emmintrin.h>


static __forceinline __m128 Value(__m128 v)
{
    return _mm_rcp_ps(v);
}

// The approximate reciprocals of nCount floats.
// 0x0000000140ED4320
void sub_0000000140ED4320(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 15) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 r[4];
            r[0] = Value(_mm_load_ps(pSrc + 0));
            r[1] = Value(_mm_load_ps(pSrc + 4));
            r[2] = Value(_mm_load_ps(pSrc + 8));
            r[3] = Value(_mm_load_ps(pSrc + 12));
            _mm_store_ps(pDst + 0, r[0]);
            _mm_store_ps(pDst + 4, r[1]);
            _mm_store_ps(pDst + 8, r[2]);
            _mm_store_ps(pDst + 12, r[3]);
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
    while (pDst < pEnd)
    {
        _mm_store_ss(pDst++, _mm_rcp_ss(_mm_load_ss(pSrc++)));
    }
}
