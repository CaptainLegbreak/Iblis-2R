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
extern "C" __m128i _mm_add_epi32(__m128i tA, __m128i tB);
extern "C" __m128i _mm_set1_epi32(int nValue);
extern "C" __m128i _mm_setr_epi32(int n0, int n1, int n2, int n3);

// Fills the first nCount ints of the array with 0, 1, 2, ...: scalar up to 16-byte alignment, four at a time, then the tail.
// 0x0000000140806140
void sub_0000000140806140(int* pValues, unsigned int nCount)
{
    int* p = pValues;
    int* pEnd = pValues + nCount;
    int* pTailEnd = pEnd;
    int nValue = 0;
    while (((unsigned long long)p & 0xF) && p < pEnd)
    {
        *p = nValue;
        ++nValue;
        ++p;
    }
    __m128i vValue = _mm_add_epi32(_mm_setr_epi32(0, 1, 2, 3), _mm_set1_epi32(nValue));
    const __m128i vStep = _mm_set1_epi32(4);
    pEnd -= 4;
    for (; p <= pEnd; p += 4)
    {
        _mm_storeu_ps((float*)p, _mm_castsi128_ps(vValue));
        vValue = _mm_add_epi32(vValue, vStep);
    }
    for (int n = (int)(p - pValues); p < pTailEnd; ++p)
        *p = n++;
}
