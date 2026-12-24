// Picks four-int vectors by index into an output array: copied from the first table, or, when blending, mixed
// between the first and the second table by a per-entry weight (truncated back to ints).
#include <emmintrin.h>

struct Vec4i_140F2CB70
{
    int a[4];
};
struct IndexArray_140F2CB70
{
    unsigned int* pData;                    // 0x00
};
struct WeightArray_140F2CB70
{
    float* pData;                           // 0x00
};

// 0x0000000140F2CB70
void sub_0000000140F2CB70(const Vec4i_140F2CB70* pFrom, const Vec4i_140F2CB70* pTo, const IndexArray_140F2CB70* pIndices, const WeightArray_140F2CB70* pWeights, Vec4i_140F2CB70* pOut, unsigned int nCount, int bBlend)
{
    if (!bBlend)
    {
        for (unsigned int i = 0; i < nCount; ++i)
            pOut[i] = pFrom[pIndices->pData[i]];
        return;
    }

    const char* pFromBytes = reinterpret_cast<const char*>(pFrom);
    const char* pToBytes = reinterpret_cast<const char*>(pTo);
    char* pOutBytes = reinterpret_cast<char*>(pOut);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nOffset = pIndices->pData[i] * 16;
        const __m128 vWeight = _mm_set1_ps(pWeights->pData[i]);
        const __m128 vFrom = _mm_cvtepi32_ps(*reinterpret_cast<const __m128i*>(pFromBytes + nOffset));
        const __m128 vTo = _mm_cvtepi32_ps(*reinterpret_cast<const __m128i*>(pToBytes + nOffset));
        *reinterpret_cast<__m128*>(pOutBytes + i * 16) = _mm_castsi128_ps(_mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(vTo, vFrom), vWeight), vFrom)));
    }
}
