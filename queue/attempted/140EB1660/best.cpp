// Copies a stream of 16-byte values, each side with its own byte stride. Equal strides are one copy; an input stride of
// zero repeats one value over a packed output.
#include <emmintrin.h>
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);   // 0x00000001415714E0

static __forceinline void Fill(float* pDst, unsigned int nCount, __m128 v)
{
    float* pEnd4 = (float*)((char*)pDst + nCount * 16);
    float* pEnd = pEnd4;
    if (((unsigned long long)pDst & 0xF) == 0)
    {
        pEnd4 -= 16;
        while (pDst <= pEnd4)
        {
            _mm_storeu_ps(pDst, v);
            _mm_storeu_ps(pDst + 4, v);
            _mm_storeu_ps(pDst + 8, v);
            _mm_storeu_ps(pDst + 12, v);
            pDst += 16;
        }
        while (pDst < pEnd)
        {
            _mm_storeu_ps(pDst, v);
            pDst += 4;
        }
    }
    else
    {
        while (pDst < pEnd)
        {
            _mm_storeu_ps(pDst, v);
            pDst += 4;
        }
    }
}

static __forceinline void CopyStrided(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int n)
{
    for (unsigned long long i = 0; i < n; ++i)
    {
        _mm_storeu_ps(pDst, _mm_loadu_ps(pSrc));
        pDst = (float*)((char*)pDst + nDstStride);
        pSrc = (const float*)((const char*)pSrc + nSrcStride);
    }
}

// 0x0000000140EB1660
void sub_0000000140EB1660(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    if (nSrcStride == nDstStride)
        memcpy(pDst, pSrc, nSrcStride * nCount);
    else if (nSrcStride == 0 && nDstStride == 16)
        Fill(pDst, nCount, _mm_loadu_ps(pSrc));
    else
        CopyStrided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
