// Lengths of a stream of 1-float vectors (the square root of the sum of the squares of its one component). A
// sibling of the 3-float lengths in 0x0000000140ECAD70, without the packed path.
#include <emmintrin.h>

static __forceinline float Dot(const float* p)
{
    float f = 0.0f;
    for (int i = 0; i < 1; ++i)
        f += p[i] * p[i];
    return f;
}

static __forceinline float Sqrt(float f)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f)));
}

static __forceinline void LengthStrided(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    const float* pEnd = (const float*)((const char*)pDst + nDstStride * nCount);
    while (pDst < pEnd)
    {
        *pDst = Sqrt(Dot(pSrc));
        pSrc = (const float*)((const char*)pSrc + nSrcStride);
        pDst = (float*)((char*)pDst + nDstStride);
    }
}

// non-original: stands for inlined code whose byte buffer the compiler dropped again; it frees the home slots as the original has them.
__forceinline void DroppedBuffer_140EBF670(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

// 0x0000000140EBF670
void sub_0000000140EBF670(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    DroppedBuffer_140EBF670(3);
    LengthStrided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
