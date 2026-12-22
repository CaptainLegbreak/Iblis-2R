#include <emmintrin.h>

static __forceinline void SignOf(__m128& v)
{
    v = _mm_or_ps(_mm_castsi128_ps(_mm_set1_epi32(1)), _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(v), 31)));
}

// Sixteen floats, moved as one value.
struct Block
{
    __m128 v[4];
};

static __forceinline __m128 Sign(__m128 v)
{
    return _mm_or_ps(_mm_castsi128_ps(_mm_set1_epi32(1)), _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(v), 31)));
}

// The sign of each of nCount values as an integer, -1 or 1.
// 0x0000000140ED5DD0
void sub_0000000140ED5DD0(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 15) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            Block tBlock = *(const Block*)pSrc;
            SignOf(tBlock.v[0]);
            SignOf(tBlock.v[1]);
            SignOf(tBlock.v[2]);
            SignOf(tBlock.v[3]);
            *(Block*)pDst = tBlock;
            pSrc += 16;
            pDst += 16;
        }
    }
    {
        const float* pEnd4 = pEnd - 4;
        while (pDst <= pEnd4)
        {
            _mm_storeu_ps(pDst, Sign(_mm_loadu_ps(pSrc)));
            pSrc += 4;
            pDst += 4;
        }
    }
    while (pDst < pEnd)
    {
        *(int*)pDst = (*(const int*)pSrc >> 31) | 1;
        ++pSrc;
        ++pDst;
    }
}
