typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { unsigned int m128i_u32[4]; } __m128i;
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_xor_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_cmpeq_epi32(__m128i a, __m128i b);
extern "C" __m128i _mm_set1_epi32(int n);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" __m128i _mm_castps_si128(__m128 a);
extern "C" int _mm_movemask_ps(__m128 a);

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
    const unsigned int* pWord = pSet->pWords;
    const unsigned int* pEnd = pWord + pSet->nWords;
    const unsigned int* pLast = pEnd - 8;
    __m128 vZero = _mm_setzero_ps();
    if (pWord <= pLast)
    {
        __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(-1));
        do
        {
            __m128 vBits = _mm_or_ps(_mm_loadu_ps((const float*)(pWord + 4)), _mm_loadu_ps((const float*)pWord));
            __m128 vZeroes = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(vBits), _mm_castps_si128(vZero)));
            if (_mm_movemask_ps(_mm_xor_ps(vOnes, vZeroes)))
                return false;
            pWord += 8;
        } while (pWord <= pLast);
    }
    for (; pWord < pEnd; ++pWord)
    {
        if (*pWord)
            return false;
    }
    return true;
}
