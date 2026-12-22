#include <emmintrin.h>

// Fills nCount 16-bit values with nValue: sixteen at a time where the place to write is aligned, then one by one.
// 0x0000000140805490
void sub_0000000140805490(unsigned short* pDest, unsigned short nValue, unsigned int nCount)
{
    const unsigned int nPair = (unsigned int)nValue << 16 | nValue;
    unsigned short* pEnd = pDest + nCount;
    unsigned short* pTailEnd = pEnd;
    // The place to write has to be even.
    if (((unsigned char)~(unsigned char)(unsigned long long)pDest) & (nCount >= 16))
    {
        const __m128i vValue = _mm_set1_epi32((int)nPair);
        if (((unsigned long long)pDest & 3) != 0)
            *pDest++ = nValue;
        pEnd -= 2;
        while (((unsigned long long)pDest & 15) != 0 && pDest <= pEnd)
        {
            *(unsigned int*)pDest = nPair;
            pDest += 2;
        }
        pEnd -= 14;
        while (pDest <= pEnd)
        {
            _mm_storeu_ps((float*)pDest, _mm_castsi128_ps(vValue));
            _mm_storeu_ps((float*)(pDest + 8), _mm_castsi128_ps(vValue));
            pDest += 16;
        }
    }
    while (pDest < pTailEnd)
        *pDest++ = nValue;
}
