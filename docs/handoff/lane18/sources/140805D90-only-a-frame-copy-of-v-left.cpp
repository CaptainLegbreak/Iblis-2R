#include <emmintrin.h>

// Fills nCount blocks of 16 bytes with the pattern's 16 bytes, past the cache.
// 0x0000000140805D90
void sub_0000000140805D90(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount)
{
    unsigned int* pEnd = (unsigned int*)((unsigned char*)pDest + (nCount << 4));
    unsigned int* pTailEnd = pEnd;
    if (((unsigned long long)pDest & 15) == 0)
    {
        pEnd -= 16;
        if (pDest <= pEnd)
        {
            const __m128 v = _mm_loadu_ps((const float*)pPattern);
            do
            {
                _mm_stream_ps((float*)pDest, v);
                _mm_stream_ps((float*)(pDest + 4), v);
                _mm_stream_ps((float*)(pDest + 8), v);
                _mm_stream_ps((float*)(pDest + 12), v);
                pDest += 16;
            } while (pDest <= pEnd);
        }
        if (pDest < pTailEnd)
        {
            const __m128 v = _mm_loadu_ps((const float*)pPattern);
            do
            {
                _mm_stream_ps((float*)pDest, v);
                pDest += 4;
            } while (pDest < pTailEnd);
        }
    }
    else if (nCount >= 4)
    {
        __m128 v = _mm_loadu_ps((const float*)pPattern);
        const unsigned int nLead = 4 - (unsigned int)(((unsigned long long)pDest >> 2) & 3);
        for (unsigned int n = 0; n < nLead; ++n)
        {
            _mm_store_ss((float*)pDest, v);
            pDest++;
            v = _mm_shuffle_ps(v, v, 0x39);
        }
        pEnd -= 4;
        while (pDest <= pEnd)
        {
            _mm_stream_ps((float*)pDest, v);
            pDest += 4;
        }
        while (pDest < pTailEnd)
        {
            _mm_store_ss((float*)pDest, v);
            pDest++;
            v = _mm_shuffle_ps(v, v, 0x39);
        }
    }
    else
    {
        const __m128 v = _mm_loadu_ps((const float*)pPattern);
        const unsigned int n0 = (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(v));
        const unsigned int n1 = (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(v, v, 0x55)));
        const unsigned int n2 = (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(v, v, 0xAA)));
        const unsigned int n3 = (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(v, v, 0xFF)));
        while (pDest < pEnd)
        {
            pDest[0] = n0;
            pDest[1] = n1;
            pDest[2] = n2;
            pDest[3] = n3;
            pDest += 4;
        }
    }
}
