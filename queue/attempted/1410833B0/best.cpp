#include <xmmintrin.h>
// Blends two streams of four-float vectors: for each index, reads both, and writes the value between them.
struct Stream_1410833B0
{
    const char* pData;                      // 0x00
    char unk0x08[4];
    unsigned int nStride;                   // 0x0C
};

// 0x00000001410833B0
bool sub_00000001410833B0(__m128* pOut, const Stream_1410833B0* pFrom, const Stream_1410833B0* pTo, const unsigned int* pIndices, const float* pBlend, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = pIndices[i];
        const __m128 vFrom = _mm_loadu_ps((const float*)(pFrom->pData + nIndex * pFrom->nStride));
        const __m128 vTo = _mm_loadu_ps((const float*)(pTo->pData + nIndex * pTo->nStride));
        _mm_storeu_ps((float*)&pOut[i], _mm_add_ps(_mm_mul_ps(_mm_sub_ps(vTo, vFrom), _mm_set1_ps(pBlend[i])), vFrom));
    }
    return true;
}
