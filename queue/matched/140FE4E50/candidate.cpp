#include <xmmintrin.h>

struct Range_140FE4E50
{
    float fMin;                                 // 0x00
    float fMax;                                 // 0x04
};

struct Span_140FE4E50
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};

// Maps every value of pIn from 0..1 onto the range and writes it to pOut, four at a time, then the rest.
// 0x0000000140FE4E50
void sub_0000000140FE4E50(const Range_140FE4E50* pRange, const Span_140FE4E50* pIn, const Span_140FE4E50* pOut)
{
    const float fMin = pRange->fMin;
    const float fSpan = pRange->fMax - fMin;
    const __m128 vSpan = _mm_set1_ps(fSpan);
    const __m128 vMin = _mm_set1_ps(fMin);
    const float* pSrc = pIn->pData;
    float* pDst = pOut->pData;
    float* pEnd = pDst + pIn->nCount;
    for (; pDst <= pEnd - 4; pDst += 4, pSrc += 4)
        _mm_storeu_ps(pDst, _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(pSrc), vSpan), vMin));
    for (; pDst < pEnd; ++pDst, ++pSrc)
        _mm_store_ss(pDst, _mm_set_ss(fSpan * *pSrc + fMin));
}
