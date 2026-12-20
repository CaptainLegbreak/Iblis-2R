// The union (bitwise OR) of a list of 64-bit masks: the single stored mask when the list is not expanded, otherwise
// all of its entries ORed with SSE, 48 bytes at a time and a masked tail.
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_load_ps(const float* p);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nMask);
extern "C" void _mm_store_ps(float* p, __m128 a);
#pragma intrinsic(_mm_setzero_ps, _mm_or_ps, _mm_and_ps, _mm_load_ps, _mm_loadu_ps, _mm_shuffle_ps, _mm_store_ps)

extern __declspec(align(16)) const float g_00000001416D1CF0[];   // 0x00000001416D1CF0

struct Mask64_14103D230
{
    unsigned long long nBits;

    Mask64_14103D230(unsigned long long nValue) : nBits(nValue) {}
};

struct MaskList_14103D230
{
    unsigned long long* pData;              // 0x00
    unsigned int nCount;                    // 0x08
    int bExpanded;                          // 0x0C
};

// 0x000000014103D230
Mask64_14103D230 sub_000000014103D230(const MaskList_14103D230* pList)
{
    const unsigned long long* pFirst = pList->pData;
    if (!pList->bExpanded)
        return Mask64_14103D230(*pFirst);
    const char* p = (const char*)pFirst;
    __m128 a = _mm_setzero_ps();
    __m128 b = _mm_setzero_ps();
    __m128 c = _mm_setzero_ps();
    const char* pEnd = (const char*)(pFirst + pList->nCount);
    if ((unsigned long long)((const float*)pEnd - (const float*)p) >= 12)
    {
        const char* pLast = pEnd - 48;
        for (; p <= pLast; p += 48)
        {
            a = _mm_or_ps(a, _mm_load_ps((const float*)p));
            b = _mm_or_ps(b, _mm_load_ps((const float*)(p + 16)));
            c = _mm_or_ps(c, _mm_load_ps((const float*)(p + 32)));
        }
    }
    if (p != pEnd)
    {
        __m128 tOnes = _mm_load_ps(g_00000001416D1CF0);
        __m128 tTail = _mm_loadu_ps(g_00000001416D1CF0 + ((unsigned int)(pEnd - p) & 0xF));
        __m128 tMask = tTail;
        if (p + 32 < pEnd)
        {
            c = _mm_or_ps(c, _mm_and_ps(tTail, _mm_load_ps((const float*)(p + 32))));
            tMask = tOnes;
        }
        if (p + 16 < pEnd)
        {
            b = _mm_or_ps(b, _mm_and_ps(tMask, _mm_load_ps((const float*)(p + 16))));
            tMask = tOnes;
        }
        a = _mm_or_ps(a, _mm_and_ps(tMask, _mm_load_ps((const float*)p)));
    }
    b = _mm_or_ps(_mm_or_ps(b, a), c);
    __m128 tAll = _mm_or_ps(_mm_shuffle_ps(b, b, 0x4E), b);
    return Mask64_14103D230(tAll.m128_u64[0]);
}
