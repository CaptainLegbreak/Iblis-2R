#include <emmintrin.h>

struct Float3
{
    float x, y, z;
};

// Twelve floats, moved as one value.
struct Block
{
    __m128 v[3];
};

static __forceinline void Gather(const Float3* pSrc, Float3* pDst, const Float3* pEnd, const unsigned int* pIndex)
{
    const Float3* pEnd4 = pEnd - 4;
    while (pDst <= pEnd4)
    {
        __m128 v[4], r[4];
        v[0] = _mm_loadu_ps((const float*)&pSrc[(int)pIndex[0]]);
        v[1] = _mm_loadu_ps((const float*)&pSrc[(int)pIndex[1]]);
        v[2] = _mm_loadu_ps((const float*)&pSrc[(int)pIndex[2]]);
        v[3] = _mm_loadu_ps((const float*)&pSrc[(int)pIndex[3]]);
        r[0] = _mm_shuffle_ps(v[0], _mm_shuffle_ps(v[0], v[1], 0x0A), 0x94);
        r[1] = _mm_shuffle_ps(v[1], v[2], 0x49);
        r[2] = _mm_shuffle_ps(_mm_shuffle_ps(v[2], v[3], 0x0A), v[3], 0x99);
        *(Block*)pDst = *(const Block*)r;
        pIndex += 4;
        pDst += 4;
    }
    while (pDst < pEnd)
    {
        *pDst = pSrc[*pIndex];
        ++pIndex;
        ++pDst;
    }
}

// Copies the vectors that a list of indices names, one after another; four at a time while there is room.
// 0x0000000140EB0E20
void sub_0000000140EB0E20(const Float3* pSrc, Float3* pDst, const Float3* pEnd, const unsigned int* pIndex)
{
    Gather(pSrc, pDst, pEnd, pIndex);
}
