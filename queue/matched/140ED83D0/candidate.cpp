#include <xmmintrin.h>

struct __declspec(align(32)) Repeat_0000000140ED83D0
{
    __m128 v[2];
    char unk0x20[0x20];
};

// A stream of vectors; one with a stride of zero repeats its first value out of aligned storage.
struct Stream_0000000140ED83D0
{
    const float* p;   // 0x00
    unsigned int nStride;   // 0x08

    __forceinline Stream_0000000140ED83D0(const float* pFrom, unsigned int nFromStride, Repeat_0000000140ED83D0& tRepeat) : p(pFrom), nStride(nFromStride)
    {
        if (nStride == 0)
        {
            __m128 v = _mm_loadu_ps(p);
            tRepeat.v[0] = v;
            tRepeat.v[1] = v;
            p = (const float*)&tRepeat;
        }
    }
};

// pDst[i] = a[i] * b[i] + c[i] over vectors of four floats; strides are in bytes, and a stride of zero repeats the one value.
// 0x0000000140ED83D0
void sub_0000000140ED83D0(float* pDst, unsigned int nDstStride, unsigned int nCount, const float* pA, unsigned int nStrideA,
    const float* pB, unsigned int nStrideB, const float* pC, unsigned int nStrideC)
{
    Repeat_0000000140ED83D0 tRA;
    Repeat_0000000140ED83D0 tRB;
    Repeat_0000000140ED83D0 tRC;
    float* pEnd = pDst + nCount * 4;
    Stream_0000000140ED83D0 tA(pA, nStrideA, tRA);
    Stream_0000000140ED83D0 tB(pB, nStrideB, tRB);
    Stream_0000000140ED83D0 tC(pC, nStrideC, tRC);
    if (tA.nStride + tB.nStride == 0)
    {
        const __m128 ab = _mm_mul_ps(_mm_load_ps(tA.p), _mm_load_ps(tB.p));
        while (pDst <= pEnd - 8)
        {
            __m128 c0 = _mm_load_ps(tC.p);
            __m128 c1 = _mm_load_ps(tC.p + 4);
            __m128 r0 = _mm_add_ps(ab, c0);
            __m128 r1 = _mm_add_ps(ab, c1);
            tC.p = (const float*)((const char*)tC.p + tC.nStride * 2);
            _mm_storeu_ps(pDst, r0);
            _mm_storeu_ps(pDst + 4, r1);
            pDst += 8;
        }
    }
    else
    {
        while (pDst <= pEnd - 8)
        {
            __m128 a0 = _mm_load_ps(tA.p);
            __m128 a1 = _mm_load_ps(tA.p + 4);
            __m128 b0 = _mm_load_ps(tB.p);
            __m128 b1 = _mm_load_ps(tB.p + 4);
            __m128 c0 = _mm_load_ps(tC.p);
            __m128 c1 = _mm_load_ps(tC.p + 4);
            __m128 r0 = _mm_add_ps(_mm_mul_ps(a0, b0), c0);
            __m128 r1 = _mm_add_ps(_mm_mul_ps(a1, b1), c1);
            tA.p = (const float*)((const char*)tA.p + tA.nStride * 2);
            tB.p = (const float*)((const char*)tB.p + tB.nStride * 2);
            tC.p = (const float*)((const char*)tC.p + tC.nStride * 2);
            _mm_storeu_ps(pDst, r0);
            _mm_storeu_ps(pDst + 4, r1);
            pDst += 8;
        }
    }
    while (pDst < pEnd)
    {
        __m128 r = _mm_add_ps(_mm_mul_ps(_mm_load_ps(tA.p), _mm_load_ps(tB.p)), _mm_load_ps(tC.p));
        _mm_storeu_ps(pDst, r);
        tA.p = (const float*)((const char*)tA.p + tA.nStride);
        tB.p = (const float*)((const char*)tB.p + tB.nStride);
        tC.p = (const float*)((const char*)tC.p + tC.nStride);
        pDst += 4;
    }
}
