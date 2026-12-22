#include <emmintrin.h>

static __forceinline float Dot(const float* p)
{
    float f = 0.0f;
    for (int i = 0; i < 3; ++i)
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
    if (nCount >= 4 && nSrcStride == sizeof(float) * 3 && nDstStride == sizeof(float))
    {
        pEnd4 -= 4;
        while (pDst <= pEnd4)
        {
            const __m128 v0 = _mm_loadu_ps(pSrc);
            const __m128 v1 = _mm_loadu_ps(pSrc + 4);
            const __m128 v2 = _mm_loadu_ps(pSrc + 8);
            const __m128 q0 = _mm_mul_ps(v0, v0);
            const __m128 q1 = _mm_mul_ps(v1, v1);
            const __m128 q2 = _mm_mul_ps(v2, v2);
            const __m128 vT1 = _mm_shuffle_ps(q1, q2, 0x9E);
            const __m128 vT0 = _mm_shuffle_ps(q0, q1, 0x49);
            const __m128 vZ = _mm_shuffle_ps(vT0, q2, 0xCD);
            const __m128 vY = _mm_shuffle_ps(vT0, vT1, 0xD8);
            const __m128 vX = _mm_shuffle_ps(q0, vT1, 0x8C);
            _mm_storeu_ps(pDst, _mm_sqrt_ps(_mm_add_ps(_mm_add_ps(vX, vY), vZ)));
            pSrc += 12;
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

// 0x0000000140ECAD70
void sub_0000000140ECAD70(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    LengthStrided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
