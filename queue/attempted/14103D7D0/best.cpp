// The intersection (bitwise AND) of a list of 128-bit masks: the single stored mask when the list is not expanded,
// otherwise all of its entries ANDed with SSE, 48 bytes at a time and a masked tail (as 0x14103D230 does with OR).
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; };
union __declspec(intrin_type) __declspec(align(16)) __m128i { char m128i_i8[16]; unsigned long long m128i_u64[2]; };
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_xor_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_load_ps(const float* p);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128i _mm_set1_epi32(int i);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
#pragma intrinsic(_mm_and_ps, _mm_or_ps, _mm_xor_ps, _mm_load_ps, _mm_loadu_ps, _mm_set1_epi32, _mm_castsi128_ps, _mm_storeu_ps)

extern __declspec(align(16)) const float g_00000001416D1CF0[];   // 0x00000001416D1CF0

struct Mask128_14103D7D0
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

struct MaskList_14103D7D0
{
    Mask128_14103D7D0* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    int bExpanded;                          // 0x0C
};

// 0x000000014103D7D0
Mask128_14103D7D0 sub_000000014103D7D0(const MaskList_14103D7D0* pList)
{
    const Mask128_14103D7D0* pFirst = pList->pData;
    if (!pList->bExpanded)
        return *pFirst;
    __m128i tOnesI = _mm_set1_epi32(-1);
    const char* p = (const char*)pFirst;
    __m128 a = _mm_castsi128_ps(tOnesI);
    __m128 b = _mm_castsi128_ps(tOnesI);
    __m128 c = _mm_castsi128_ps(tOnesI);
    __m128 tAllOnes = _mm_castsi128_ps(tOnesI);
    const char* pEnd = (const char*)(pFirst + pList->nCount);
    if ((unsigned long long)((const float*)pEnd - (const float*)p) >= 12)
    {
        const char* pLast = pEnd - 48;
        for (; p <= pLast; p += 48)
        {
            a = _mm_and_ps(a, _mm_load_ps((const float*)p));
            b = _mm_and_ps(b, _mm_load_ps((const float*)(p + 16)));
            c = _mm_and_ps(c, _mm_load_ps((const float*)(p + 32)));
        }
    }
    if (p != pEnd)
    {
        __m128 tOnes = _mm_load_ps(g_00000001416D1CF0);
        __m128 tMask = _mm_loadu_ps(g_00000001416D1CF0 + ((unsigned int)(pEnd - p) & 0xF));
        if (p + 32 < pEnd)
        {
            __m128 t = _mm_xor_ps(tAllOnes, tMask);
            tMask = tOnes;
            c = _mm_and_ps(c, _mm_or_ps(t, _mm_load_ps((const float*)(p + 32))));
        }
        if (p + 16 < pEnd)
        {
            __m128 t = _mm_xor_ps(tAllOnes, tMask);
            tMask = tOnes;
            b = _mm_and_ps(b, _mm_or_ps(t, _mm_load_ps((const float*)(p + 16))));
        }
        a = _mm_and_ps(a, _mm_or_ps(_mm_xor_ps(tAllOnes, tMask), _mm_load_ps((const float*)p)));
    }
    b = _mm_and_ps(_mm_and_ps(b, a), c);
    Mask128_14103D7D0 tResult;
    _mm_storeu_ps((float*)&tResult, b);
    return tResult;
}
