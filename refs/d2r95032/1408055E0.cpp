#include <emmintrin.h>

// Fills nCount 32-bit entries with one value; from eight entries on it writes past the cache, 32 bytes at a time.
// 0x00000001408055E0
void sub_00000001408055E0(unsigned int* pDst, unsigned int nValue, unsigned int nCount)
{
    unsigned int* pLast = pDst + nCount;
    unsigned int* const pEnd = pLast;
    if (((((unsigned long long)pDst & 3) == 0) & (nCount >= 8)) != 0)
    {
        const __m128 tValue = _mm_castsi128_ps(_mm_set1_epi32(nValue));
        while (((unsigned long long)pDst & 0xF) != 0 && pDst < pEnd)
            *pDst++ = nValue;
        pLast -= 8;
        for (; pDst <= pLast; pDst += 8)
        {
            _mm_stream_ps((float*)pDst, tValue);
            _mm_stream_ps((float*)(pDst + 4), tValue);
        }
    }
    while ((char*)pDst < (char*)pEnd)
    {
        _mm_store_ss((float*)pDst, _mm_castsi128_ps(_mm_cvtsi32_si128(nValue)));
        ++pDst;
    }
}
