#include <emmintrin.h>
#include <math.h>

static __forceinline float Dot(const float* p)
{
    float f = 0.0f;
    for (int i = 0; i < 2; ++i)
        f += p[i] * p[i];
    return f;
}

static __forceinline float Sqrt(float f)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f)));
}

static __forceinline void LengthStrided(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    const float* pEnd4 = (const float*)((const char*)pDst + nDstStride * nCount);
    const float* pEnd = pEnd4;
    if (nCount >= 4 && nSrcStride == sizeof(float) * 2 && nDstStride == sizeof(float))
    {
        pEnd4 -= 4;
        while (pDst <= pEnd4)
        {
            const __m128 vA = _mm_loadu_ps(pSrc);
            const __m128 vB = _mm_loadu_ps(pSrc + 4);
            const __m128 vA2 = _mm_mul_ps(vA, vA);
            const __m128 vB2 = _mm_mul_ps(vB, vB);
            _mm_storeu_ps(pDst, _mm_sqrt_ps(_mm_add_ps(_mm_shuffle_ps(vA2, vB2, 0x88), _mm_shuffle_ps(vA2, vB2, 0xDD))));
            pSrc += 8;
            pDst += 4;
        }
    }
    while (pDst < pEnd)
    {
        *pDst = Sqrt(Dot(pSrc));
        pSrc = (const float*)((const char*)pSrc + nSrcStride);
        pDst = (float*)((char*)pDst + nDstStride);
    }
}

// 0x0000000140EC51D0
void sub_0000000140EC51D0(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    LengthStrided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
