#include <emmintrin.h>

// Fills nCount 64-bit entries with one value; from four entries on it writes past the cache, 32 bytes at a time.
// 0x0000000140805A40
void sub_0000000140805A40(unsigned long long* pDst, unsigned long long nValue, unsigned int nCount)
{
    unsigned long long* pLast = pDst + nCount;
    unsigned long long* const pEnd = pLast;
    if (((((unsigned long long)pDst & 7) == 0) & (nCount >= 4)) != 0)
    {
        while (((unsigned long long)pDst & 0xF) != 0 && pDst < pEnd)
            *pDst++ = nValue;
        const __m128i tLow = _mm_cvtsi32_si128((int)nValue);
        const __m128i tHigh = _mm_cvtsi32_si128((int)(nValue >> 32));
        const __m128i tPair = _mm_unpacklo_epi32(tLow, tHigh);
        const __m128 tValue = _mm_castsi128_ps(_mm_unpacklo_epi64(tPair, tPair));
        pLast -= 4;
        for (; pDst <= pLast; pDst += 4)
        {
            _mm_stream_ps((float*)pDst, tValue);
            _mm_stream_ps((float*)(pDst + 2), tValue);
        }
    }
    while ((char*)pDst < (char*)pEnd)
    {
        _mm_storel_epi64((__m128i*)pDst, _mm_cvtsi64_si128(nValue));
        ++pDst;
    }
}
