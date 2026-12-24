#include <xmmintrin.h>

struct Interface_140FF65C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Begin();
};

struct Span_140FF65C0
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
};

struct Blender_140FF65C0
{
    Interface_140FF65C0* pInterface;        // 0x00

    void Lerp(Span_140FF65C0* pOut, const float* pFrom, unsigned int nFromStride, const float* pTo, unsigned int nToStride);
};

// 0x0000000140FF65C0
void Blender_140FF65C0::Lerp(Span_140FF65C0* pOut, const float* pFrom, unsigned int nFromStride, const float* pTo, unsigned int nToStride)
{
    pInterface->Begin();
    float* pCur = pOut->pData;
    float* const pEnd = pCur + pOut->nCount;
    if ((nFromStride | nToStride) == 0)
    {
        const __m128 tFrom0 = _mm_loadu_ps(pFrom);
        const __m128 tFrom1 = _mm_loadu_ps(pFrom + 4);
        const __m128 tFrom2 = _mm_loadu_ps(pFrom + 8);
        const __m128 tDelta0 = _mm_sub_ps(_mm_loadu_ps(pTo), tFrom0);
        const __m128 tDelta1 = _mm_sub_ps(_mm_loadu_ps(pTo + 4), tFrom1);
        const __m128 tDelta2 = _mm_sub_ps(_mm_loadu_ps(pTo + 8), tFrom2);
        for (; pCur <= pEnd - 12; pCur += 12)
        {
            const __m128 tOut0 = _mm_add_ps(_mm_mul_ps(tDelta0, *(const __m128*)(pCur)), tFrom0);
            const __m128 tOut1 = _mm_add_ps(_mm_mul_ps(tDelta1, *(const __m128*)(pCur + 4)), tFrom1);
            const __m128 tOut2 = _mm_add_ps(_mm_mul_ps(tDelta2, *(const __m128*)(pCur + 8)), tFrom2);
            _mm_storeu_ps(pCur, tOut0);
            _mm_storeu_ps(pCur + 4, tOut1);
            _mm_storeu_ps(pCur + 8, tOut2);
        }
    }
    else
    {
        for (; pCur <= pEnd - 12; pCur += 12)
        {
            const __m128 tOut0 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(pTo), *(const __m128*)(pFrom)), *(const __m128*)(pCur)), *(const __m128*)(pFrom));
            const __m128 tOut1 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(pTo + 4), *(const __m128*)(pFrom + 4)), *(const __m128*)(pCur + 4)), *(const __m128*)(pFrom + 4));
            const __m128 tOut2 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(pTo + 8), *(const __m128*)(pFrom + 8)), *(const __m128*)(pCur + 8)), *(const __m128*)(pFrom + 8));
            pTo = (const float*)((const char*)pTo + nToStride);
            pFrom = (const float*)((const char*)pFrom + nFromStride);
            _mm_storeu_ps(pCur, tOut0);
            _mm_storeu_ps(pCur + 4, tOut1);
            _mm_storeu_ps(pCur + 8, tOut2);
        }
    }
    for (; pCur < pEnd; ++pCur, ++pFrom, ++pTo)
        *pCur = *pCur * (*pTo - *pFrom) + *pFrom;
}
