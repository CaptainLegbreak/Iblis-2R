#include <emmintrin.h>

struct BitSet_1407E3060
{
    unsigned int* pWords;   // 0x00
    unsigned int nWords;    // 0x08
    int nExtra;             // 0x0C
};

// True when every word of the set is zero, eight words at a time with SSE, then the rest one by one.
// 0x00000001407E3060
bool sub_00000001407E3060(void* pThis, const BitSet_1407E3060* pSet)
{
    if (pSet->nExtra == 0 && *pSet->pWords == 0)
        return true;
    const __m128 vZero = _mm_setzero_ps();
    const unsigned int* pWord = pSet->pWords;
    const unsigned int* pEnd = pWord + pSet->nWords;
    const unsigned int* pLast = pEnd - 8;
    while (pWord <= pLast)
    {
        __m128 v[2];
        v[0] = _mm_load_ps((const float*)pWord);
        v[1] = _mm_load_ps((const float*)(pWord + 4));
        __m128 r[1];
        r[0] = _mm_or_ps(v[1], v[0]);
        r[0] = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(r[0]), _mm_castps_si128(vZero)));
        r[0] = _mm_xor_ps(_mm_castsi128_ps(_mm_set1_epi32(-1)), r[0]);
        if (_mm_movemask_ps(r[0]))
            return false;
        pWord += 8;
    }
    for (; pWord < pEnd; ++pWord)
    {
        if (*pWord)
            return false;
    }
    return true;
}
