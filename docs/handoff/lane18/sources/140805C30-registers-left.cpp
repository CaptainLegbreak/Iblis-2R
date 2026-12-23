#include <xmmintrin.h>

// Fills nCount groups of three words with the pattern's three words: twelve words at a time once the place to write is aligned,
// then four, then one. The long runs go past the cache.
// 0x0000000140805C30
void sub_0000000140805C30(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount)
{
    unsigned int* pEnd = pDest + nCount * 3;
    unsigned int* pTailEnd = pEnd;
    if (((unsigned long long)pDest & 3) == 0 && nCount >= 4)
    {
        // The pattern twice over and one word more, so that it can be read from any of its three words.
        const unsigned int b = pPattern[1], a = pPattern[0], c = pPattern[2];
        unsigned int aWords[7] = { a, b, c, a, b, c, a };
        unsigned int* pWord = aWords;
        while (((unsigned long long)pDest & 15) != 0 && pWord < aWords + 3)
            *pDest++ = *pWord++;
        __m128 v0;
        v0 = _mm_load_ps((const float*)pWord);
        __m128 v1;
        v1 = _mm_shuffle_ps(v0, v0, 0x49);
        __m128 v2;
        v2 = _mm_shuffle_ps(v1, v1, 0x49);
        pEnd -= 12;
        while (pDest <= pEnd)
        {
            _mm_stream_ps((float*)pDest, v0);
            _mm_stream_ps((float*)(pDest + 4), v1);
            _mm_stream_ps((float*)(pDest + 8), v2);
            pDest += 12;
        }
        if (pDest + 4 <= pTailEnd)
        {
            _mm_stream_ps((float*)pDest, v0);
            pDest += 4;
            v0 = v1;
            if (pDest + 4 <= pTailEnd)
            {
                _mm_stream_ps((float*)pDest, v1);
                pDest += 4;
                v0 = v2;
            }
        }
        while (pDest < pTailEnd)
        {
            _mm_store_ss((float*)pDest, v0);
            pDest++;
            v0 = _mm_shuffle_ps(v0, v0, 0x39);
        }
    }
    else if (pDest < pEnd)
    {
        const unsigned int n0 = pPattern[0];
        const unsigned int n1 = pPattern[1];
        const unsigned int n2 = pPattern[2];
        do
        {
            pDest[0] = n0;
            pDest[1] = n1;
            pDest[2] = n2;
            pDest += 3;
        } while (pDest < pEnd);
    }
}
