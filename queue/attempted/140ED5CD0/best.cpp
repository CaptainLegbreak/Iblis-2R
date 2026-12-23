#include <emmintrin.h>

static __forceinline void AbsOf(__m128& v)
{
    const __m128i s = _mm_srai_epi32(_mm_castps_si128(v), 31);
    v = _mm_castsi128_ps(_mm_sub_epi32(_mm_xor_si128(_mm_castps_si128(v), s), s));
}

// Sixteen floats, moved as one value.
struct Block
{
    __m128 v[4];
};

static __forceinline __m128i Abs(__m128i v)
{
    const __m128i s = _mm_srai_epi32(v, 31);
    return _mm_sub_epi32(_mm_xor_si128(v, s), s);
}

// The absolute values of nCount integers.
// 0x0000000140ED5CD0
void sub_0000000140ED5CD0(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 15) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            Block tBlock = *(const Block*)pSrc;
            AbsOf(tBlock.v[0]);
            AbsOf(tBlock.v[1]);
            AbsOf(tBlock.v[2]);
            AbsOf(tBlock.v[3]);
            *(Block*)pDst = tBlock;
            pSrc += 16;
            pDst += 16;
        }
    }
    {
        const float* pEnd4 = pEnd - 4;
        while (pDst <= pEnd4)
        {
            _mm_storeu_si128((__m128i*)pDst, Abs(_mm_castps_si128(_mm_loadu_ps(pSrc))));
            pSrc += 4;
            pDst += 4;
        }
    }
    while (pDst < pEnd)
    {
        *(int*)pDst++ = _mm_cvtsi128_si32(Abs(_mm_set1_epi32(*(const int*)pSrc++)));
    }
}
