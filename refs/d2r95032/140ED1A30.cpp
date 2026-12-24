#include <emmintrin.h>

struct Block2
{
    __m128 v[2];
};

static __forceinline float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// The smaller of each of nCount pairs of floats: twelve at a time, four at a time, one at a time. The second array is
// one value of four floats when bOne is set; nStride is its step in bytes otherwise.
// 0x0000000140ED1A30
void sub_0000000140ED1A30(float* pDst, const float* pA, const float* pB, unsigned int nCount, unsigned int nStride, bool bOne)
{
    const unsigned long long nStep = nStride & 0x30;
    const float* pEnd = pDst + nCount;
    const float* pEnd12 = pEnd - 12;
    if (bOne)
    {
        __m128 b[1];
        b[0] = _mm_loadu_ps(pB);
        while (pDst <= pEnd12)
        {
            __m128 a[3], r[3];
            a[0] = _mm_loadu_ps(pA);
            a[1] = _mm_loadu_ps(pA + 4);
            a[2] = _mm_loadu_ps(pA + 8);
            r[0] = _mm_min_ps(a[0], b[0]);
            r[1] = _mm_min_ps(a[1], b[0]);
            r[2] = _mm_min_ps(a[2], b[0]);
            _mm_storeu_ps(pDst, r[0]);
            *(Block2*)(pDst + 4) = *(const Block2*)&r[1];
            pA += 12;
            pDst += 12;
        }
    }
    else
    {
        while (pDst <= pEnd12)
        {
            __m128 a[3], r[3];
            a[0] = _mm_loadu_ps(pA);
            a[1] = _mm_loadu_ps(pA + 4);
            a[2] = _mm_loadu_ps(pA + 8);
            r[0] = _mm_min_ps(a[0], _mm_load_ps(pB));
            r[1] = _mm_min_ps(a[1], _mm_load_ps(pB + 4));
            r[2] = _mm_min_ps(a[2], _mm_load_ps(pB + 8));
            pB = (const float*)((const char*)pB + nStep);
            _mm_storeu_ps(pDst, r[0]);
            *(Block2*)(pDst + 4) = *(const Block2*)&r[1];
            pA += 12;
            pDst += 12;
        }
    }
    {
        const float* pEnd4 = pEnd - 4;
        while (pDst <= pEnd4)
        {
            __m128 a[1], b[1];
            a[0] = _mm_loadu_ps(pA);
            b[0] = _mm_loadu_ps(pB);
            pA += 4;
            pB += 4;
            _mm_storeu_ps(pDst, _mm_min_ps(a[0], b[0]));
            pDst += 4;
        }
    }
    while (pDst < pEnd)
    {
        *pDst++ = Min(*pA++, *pB++);
    }
}
