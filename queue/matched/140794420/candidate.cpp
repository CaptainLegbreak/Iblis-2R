typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
} __m128i;

typedef union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
} __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);
extern "C" __m128 _mm_castsi128_ps(__m128i tValue);
extern "C" __m128i _mm_set1_epi32(int nValue);

// Fills nCount ints with nValue: when the array is int-aligned and holds at least 8, scalar up to 16-byte
// alignment and then eight at a time; the rest one at a time.
// 0x0000000140794420
void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount)
{
    unsigned int* p = pValues;
    unsigned int* pEnd = pValues + nCount;
    unsigned int* pTailEnd = pEnd;
    if ((((unsigned long long)p & 3) == 0) & (nCount >= 8))
    {
        __m128i vValue = _mm_set1_epi32((int)nValue);
        while (((unsigned long long)p & 0xF) && p < pEnd)
        {
            *p = nValue;
            ++p;
        }
        pEnd -= 8;
        for (; p <= pEnd; p += 8)
        {
            _mm_storeu_ps((float*)p, _mm_castsi128_ps(vValue));
            _mm_storeu_ps((float*)(p + 4), _mm_castsi128_ps(vValue));
        }
    }
    for (; p < pTailEnd; ++p)
        *p = nValue;
}
