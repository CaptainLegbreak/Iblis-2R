// Sums a run of int pairs. When the run says every element is the same, the sum is the first pair times the count;
// otherwise it adds three 16-byte lanes at a time, masks the last partial block through a mask table, and folds
// the lanes down to one pair.
#include <emmintrin.h>

typedef __declspec(align(16)) float AlignedFloat_141040210;
extern const AlignedFloat_141040210 g_00000001416D1CF0[];   // 0x00000001416D1CF0
// The lane masks; the first block is all ones.

struct Int2_141040210
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};

struct Run_141040210
{
    const Int2_141040210* pData;            // 0x00
    unsigned int nCount;                    // 0x08
    int bMixed;                             // 0x0C
};

inline __m128i SumInts_141040210(const int* pBegin, const int* pEnd)
{
    __m128i a = _mm_setzero_si128();
    __m128i b = _mm_setzero_si128();
    __m128i c = _mm_setzero_si128();
    const char* p = (const char*)pBegin;
    const char* pLast = (const char*)pEnd;
    if ((unsigned long long)(pEnd - pBegin) >= 12)
    {
        for (; p <= pLast - 0x30; p += 0x30)
        {
            a = _mm_add_epi32(a, *(const __m128i*)p);
            b = _mm_add_epi32(b, *(const __m128i*)(p + 0x10));
            c = _mm_add_epi32(c, *(const __m128i*)(p + 0x20));
        }
    }
    if (p != pLast)
    {
        __m128 ones = _mm_load_ps(g_00000001416D1CF0);
        __m128 mask = _mm_loadu_ps(g_00000001416D1CF0 + (((int)pLast - (int)p) & 0xF));
        if (p + 0x20 < pLast)
        {
            c = _mm_add_epi32(c, _mm_castps_si128(_mm_and_ps(mask, *(const __m128*)(p + 0x20))));
            mask = ones;
        }
        if (p + 0x10 < pLast)
        {
            b = _mm_add_epi32(b, _mm_castps_si128(_mm_and_ps(mask, *(const __m128*)(p + 0x10))));
            mask = ones;
        }
        a = _mm_add_epi32(a, _mm_castps_si128(_mm_and_ps(mask, *(const __m128*)p)));
    }
    return _mm_add_epi32(_mm_add_epi32(b, a), c);
}

// 0x0000000141040210
Int2_141040210* sub_0000000141040210(Int2_141040210* pOut, const Run_141040210* pRun)
{
    if (!pRun->bMixed)
    {
        const Int2_141040210* pFirst = pRun->pData;
        int nCount = pRun->nCount;
        pOut->x = nCount * pFirst->x;
        pOut->y = nCount * pFirst->y;
        return pOut;
    }

    __m128i sum = SumInts_141040210((const int*)pRun->pData, (const int*)pRun->pData + 2 * (unsigned long long)pRun->nCount);
    __m128i fold = _mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(sum), _mm_castsi128_ps(sum), 0x4E)), sum);
    union
    {
        __m128i v;
        Int2_141040210 t;
    } u;
    u.v = fold;
    *pOut = u.t;
    return pOut;
}
