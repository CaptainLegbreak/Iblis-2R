#include <xmmintrin.h>

struct Interface_140FF65C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void FillUnit(const struct List_140F95A80* pOut);   // 0x28
};
struct List_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Random_140FF65C0
{
    Interface_140FF65C0* pGenerator;        // 0x00
};

// Fills a list with random numbers from 0 to 1 and scales them into their ranges. The lower and upper limits come in
// blocks of twelve numbers, a stride of 0 repeats the same block.
// 0x0000000140FF65C0
void sub_0000000140FF65C0(void* pRandom, const List_140F95A80* pOut, const float* pFrom, unsigned int nFromStride, const float* pTo, unsigned int nToStride)
{
    static_cast<Random_140FF65C0*>(pRandom)->pGenerator->FillUnit(pOut);
    float* pCur = static_cast<float*>(pOut->pData);
    const float* const pEnd = pCur + pOut->nCount;
    const float* pStop = pCur + pOut->nCount;
    if ((nFromStride | nToStride) == 0)
    {
        const __m128 tFrom0 = _mm_load_ps(pFrom);
        const __m128 tFrom1 = _mm_load_ps(pFrom + 4);
        const __m128 tFrom2 = _mm_load_ps(pFrom + 8);
        const __m128 tTo0 = _mm_load_ps(pTo);
        const __m128 tTo1 = _mm_load_ps(pTo + 4);
        const __m128 tTo2 = _mm_load_ps(pTo + 8);
        pStop -= 12;
        for (; pCur <= pStop; pCur += 12)
        {
            __m128 a[3];
            a[0] = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(tTo0, tFrom0), *(const __m128*)(pCur)), tFrom0);
            a[1] = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(tTo1, tFrom1), *(const __m128*)(pCur + 4)), tFrom1);
            a[2] = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(tTo2, tFrom2), *(const __m128*)(pCur + 8)), tFrom2);
            _mm_storeu_ps(pCur, a[0]);
            _mm_storeu_ps(pCur + 4, a[1]);
            _mm_storeu_ps(pCur + 8, a[2]);
        }
    }
    else
    {
        pStop -= 12;
        for (; pCur <= pStop; pCur += 12)
        {
            __m128 a[3];
            a[0] = _mm_sub_ps(_mm_load_ps(pTo), *(const __m128*)(pFrom));
            a[1] = _mm_sub_ps(_mm_load_ps(pTo + 4), *(const __m128*)(pFrom + 4));
            a[2] = _mm_sub_ps(_mm_load_ps(pTo + 8), *(const __m128*)(pFrom + 8));
            a[0] = _mm_add_ps(_mm_mul_ps(a[0], *(const __m128*)(pCur)), *(const __m128*)(pFrom));
            a[1] = _mm_add_ps(_mm_mul_ps(a[1], *(const __m128*)(pCur + 4)), *(const __m128*)(pFrom + 4));
            a[2] = _mm_add_ps(_mm_mul_ps(a[2], *(const __m128*)(pCur + 8)), *(const __m128*)(pFrom + 8));
            pTo = (const float*)((const char*)pTo + nToStride);
            pFrom = (const float*)((const char*)pFrom + nFromStride);
            _mm_storeu_ps(pCur, a[0]);
            _mm_storeu_ps(pCur + 4, a[1]);
            _mm_storeu_ps(pCur + 8, a[2]);
        }
    }
    for (; pCur < pEnd; ++pCur, ++pFrom, ++pTo)
    {
        const __m128 f = _mm_load_ss(pFrom);
        _mm_store_ss(pCur, _mm_add_ss(_mm_mul_ss(_mm_load_ss(pCur), _mm_sub_ss(_mm_load_ss(pTo), f)), f));
    }
}
