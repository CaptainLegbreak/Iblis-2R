#include <emmintrin.h>

// Lane masks for a partial last vector: the first four ints are all ones.
extern const int g_00000001416D1CF0[];   // 0x00000001416D1CF0

struct Int_141040120
{
    int nValue;
};

// A run of values: an array of nCount values, or (when bArray is 0) one value standing for nCount copies.
struct Values_141040120
{
    const int* pData;               // 0x00
    unsigned int nCount;            // 0x08
    unsigned int bArray;            // 0x0C
};

// The sum of the values, twelve at a time with a masked tail, then across the lanes.
// 0x0000000141040120
Int_141040120 sub_0000000141040120(const Values_141040120* pValues)
{
    Int_141040120 tSum;
    if (!pValues->bArray)
    {
        tSum.nValue = pValues->nCount * *pValues->pData;
        return tSum;
    }
    __m128i vFirst = _mm_setzero_si128();
    __m128i vSecond = _mm_setzero_si128();
    __m128i vThird = _mm_setzero_si128();
    const __m128i* pVector = reinterpret_cast<const __m128i*>(pValues->pData);
    const __m128i* pEnd = reinterpret_cast<const __m128i*>(pValues->pData + pValues->nCount);
    if (reinterpret_cast<const int*>(pEnd) - reinterpret_cast<const int*>(pVector) >= 12)
    {
        for (; pVector <= pEnd - 3; pVector += 3)
        {
            vFirst = _mm_add_epi32(vFirst, pVector[0]);
            vSecond = _mm_add_epi32(vSecond, pVector[1]);
            vThird = _mm_add_epi32(vThird, pVector[2]);
        }
    }
    if (pVector != pEnd)
    {
        const __m128 vAll = _mm_load_ps(reinterpret_cast<const float*>(g_00000001416D1CF0));
        __m128 vMask = _mm_loadu_ps(reinterpret_cast<const float*>(
            g_00000001416D1CF0 + ((static_cast<int>(reinterpret_cast<unsigned long long>(pEnd)) -
                                   static_cast<int>(reinterpret_cast<unsigned long long>(pVector))) & 15)));
        if (pVector + 2 < pEnd)
        {
            vThird = _mm_add_epi32(vThird, _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(reinterpret_cast<const float*>(pVector + 2)))));
            vMask = vAll;
        }
        if (pVector + 1 < pEnd)
        {
            vSecond = _mm_add_epi32(vSecond, _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(reinterpret_cast<const float*>(pVector + 1)))));
            vMask = vAll;
        }
        vFirst = _mm_add_epi32(vFirst, _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(reinterpret_cast<const float*>(pVector)))));
    }
    __m128i vTotal = _mm_add_epi32(_mm_add_epi32(vSecond, vFirst), vThird);
    __m128 vTotalF = _mm_castsi128_ps(vTotal);
    vTotal = _mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(vTotalF, vTotalF, 0x4E)), vTotal);
    vTotalF = _mm_castsi128_ps(vTotal);
    vTotal = _mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(vTotalF, vTotalF, 0xB1)), vTotal);
    tSum.nValue = vTotal.m128i_i32[0];
    return tSum;
}
