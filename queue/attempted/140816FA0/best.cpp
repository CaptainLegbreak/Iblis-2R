// Fills a float span with uniform values in [0, 1) from a 624-word random state, four at a time from 16-byte aligned
// words: each word's low 23 bits become the mantissa of a float in [1, 2), minus 1.
#include <xmmintrin.h>
struct State_1408088E0;
void sub_00000001408088E0(State_1408088E0* pState);   // 0x00000001408088E0
extern const __m128 g_0000000141825180;   // 0x0000000141825180
extern const __m128 g_000000014165B880;   // 0x000000014165B880

struct Random_140816FA0
{
    unsigned int* pState;                   // 0x00
    unsigned int nIndex;                    // 0x08
};

struct FloatSpan_140816FA0
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
};

// 0x0000000140816FA0
void sub_0000000140816FA0(Random_140816FA0* pRandom, const FloatSpan_140816FA0* pSpan)
{
    unsigned int nLeft = pSpan->nCount;
    float* pOut = pSpan->pData;
    unsigned int nIndex = pRandom->nIndex;
    const __m128 tOne = g_0000000141825180;
    const __m128 tMask = g_000000014165B880;
    while (nLeft)
    {
        nIndex = (nIndex + 3) & ~3u;
        int nAvailable = 0x270 - nIndex;
        if (nAvailable <= 0)
        {
            sub_00000001408088E0((State_1408088E0*)pRandom->pState);
            nIndex = 0;
            nAvailable = 0x270;
        }
        unsigned int nTake = nLeft < (unsigned int)nAvailable ? nLeft : (unsigned int)nAvailable;
        const __m128* pWord = (const __m128*)(pRandom->pState + nIndex);
        const __m128* pEnd = (const __m128*)(pRandom->pState + nIndex + nTake);
        nLeft -= nTake;
        nIndex += nTake;
        const __m128* pLast = (const __m128*)((const float*)pEnd - 4);
        for (; pWord <= pLast; ++pWord)
        {
            nTake -= 4;
            _mm_storeu_ps(pOut, _mm_sub_ps(_mm_or_ps(_mm_and_ps(tMask, *pWord), tOne), tOne));
            pOut += 4;
        }
        if (pWord < pEnd)
        {
            __m128 v = _mm_sub_ps(_mm_or_ps(_mm_and_ps(tMask, *pWord), tOne), tOne);
            nTake &= 3;
            if (--nTake == 0)
                _mm_store_ss(pOut, v);
            else
            {
                _mm_storel_pi((__m64*)pOut, v);
                if (nTake != 1)
                    _mm_store_ss(pOut + 2, _mm_movehl_ps(v, v));
            }
        }
    }
    pRandom->nIndex = nIndex;
}
