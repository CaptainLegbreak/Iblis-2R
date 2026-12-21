// 0x00000001410828E0  writes the same run of floats to two buffers, from a source array or, when the source does not
// advance, from its first value repeated; eight floats at a time, then one at a time.

#include <xmmintrin.h>

struct FloatSource_1410828E0
{
    const float* pData;     // 0x00
    unsigned int nCount;    // 0x08
    int bAdvance;           // 0x0C
};

// 0x00000001410828E0
void sub_00000001410828E0(float* pFirst, float* pSecond, const FloatSource_1410828E0* pSource)
{
    unsigned int nCount = pSource->nCount;
    int bAdvance = pSource->bAdvance;
    const float* pIn = pSource->pData;
    float* pEnd = pFirst + nCount;
    __m128 aRepeated[2];
    if (!bAdvance)
    {
        __m128 vValue = _mm_set1_ps(*pIn);
        aRepeated[0] = vValue;
        aRepeated[1] = vValue;
        pIn = (const float*)aRepeated;
    }
    for (; pFirst < pEnd - 8; pFirst += 8, pSecond += 8)
    {
        __m128 v0 = _mm_loadu_ps(pIn);
        __m128 v1 = _mm_loadu_ps(pIn + 4);
        pIn += bAdvance ? 8 : 0;
        _mm_storeu_ps(pFirst, v0);
        _mm_storeu_ps(pSecond, v0);
        _mm_storeu_ps(pFirst + 4, v1);
        _mm_storeu_ps(pSecond + 4, v1);
    }
    for (; pFirst < pEnd; ++pFirst, ++pSecond)
    {
        float f = *pIn;
        *pFirst = f;
        *pSecond = f;
        pIn += (bAdvance != 0);
    }
}
