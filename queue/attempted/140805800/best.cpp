#include <xmmintrin.h>

// Fills nCount groups of three 16-bit values with the pattern's three values: twenty-four at a time where the place
// to write is aligned, then eight, then two, then the last one. The aligned stores go past the cache.
// 0x0000000140805800
void sub_0000000140805800(unsigned short* pDest, const unsigned short* pPattern, unsigned int nCount)
{
    unsigned short* pEnd = pDest + nCount * 3;
    unsigned short* pTailEnd = pEnd;
    if ((unsigned char)~(unsigned char)(unsigned long long)pDest & (unsigned char)(nCount >= 8))
    {
        // The pattern two values to a word, with enough of it repeated that it can be read from any place in its first four words.
        const unsigned int b = pPattern[1], c = pPattern[2], a = pPattern[0];
        unsigned int aWords[8] = {
            b << 16 | a, a << 16 | c, c << 16 | b, b << 16 | a,
            a << 16 | c, c << 16 | b, b << 16 | a, a << 16 | c
        };
        const unsigned short* pWord = (const unsigned short*)aWords;
        while (((unsigned long long)pDest & 15) != 0 && pWord < (const unsigned short*)(aWords + 4))
            *pDest++ = *pWord++;
        __m128 v0 = _mm_loadu_ps((const float*)pWord);
        __m128 v1 = _mm_shuffle_ps(v0, v0, 0x49);
        pEnd -= 24;
        while (pDest <= pEnd)
        {
            _mm_stream_ps((float*)pDest, v0);
            _mm_stream_ps((float*)(pDest + 8), v1);
            _mm_stream_ps((float*)(pDest + 16), v1);
            pDest += 24;
        }
        unsigned short* pStop = pTailEnd;
        if (pDest + 8 <= pTailEnd)
        {
            _mm_stream_ps((float*)pDest, v0);
            pDest += 8;
            v0 = v1;
            if (pDest + 8 <= pTailEnd)
            {
                _mm_stream_ps((float*)pDest, v1);
                pDest += 8;
            }
        }
        pTailEnd -= 2;
        while (pDest <= pTailEnd)
        {
            _mm_store_ss((float*)pDest, v0);
            pDest += 2;
            v0 = _mm_shuffle_ps(v0, v0, 0x39);
        }
        if (pDest < pStop)
            *pDest = (unsigned short)c;
    }
    else if (pDest < pEnd)
    {
        const unsigned short n0 = pPattern[0];
        const unsigned short n1 = pPattern[1];
        const unsigned short n2 = pPattern[2];
        do
        {
            pDest[0] = n0;
            pDest[1] = n1;
            pDest[2] = n2;
            pDest += 3;
        } while (pDest < pEnd);
    }
}
