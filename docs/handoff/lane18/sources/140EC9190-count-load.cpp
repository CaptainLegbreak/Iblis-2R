#include <emmintrin.h>

extern const __m128 g_00000001416CE740;   // 0x00000001416CE740
extern const __m128 g_00000001416CE770;   // 0x00000001416CE770
extern const __m128 g_00000001416CEAB0;   // 0x00000001416CEAB0
extern const __m128 g_00000001416CEAC0;   // 0x00000001416CEAC0

void sub_0000000140ED3D40(float* pDst, const float* pSrc, unsigned int nCount);   // 0x0000000140ED3D40

template <int nLane>
static __forceinline __m128 Splat(__m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(nLane, nLane, nLane, nLane));
}

static __forceinline __m128 Floor(__m128 v)
{
    const __m128 t = _mm_add_ps(_mm_sub_ps(_mm_add_ps(v, g_00000001416CEAC0), g_00000001416CEAB0), g_00000001416CEAC0);
    return _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(v, t), _mm_set1_ps(-1.0f)), t);
}

// 2 to the power v: the whole part goes into the exponent bits, a cubic gives the rest.
static __forceinline __m128 Exp2(__m128 v)
{
    const __m128 vRange = g_00000001416CE740;
    const __m128 vMax = Splat<1>(vRange);
    const __m128 vBias = Splat<2>(vRange);
    const __m128 vMin = Splat<0>(vRange);
    v = _mm_max_ps(_mm_min_ps(v, vMax), vMin);
    const __m128 vWhole = Floor(v);
    v = _mm_sub_ps(v, vWhole);
    const __m128 vScale = _mm_castsi128_ps(_mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vWhole), _mm_castps_si128(vBias)), 23));
    const __m128 vPoly = g_00000001416CE770;
    const __m128 v2 = _mm_mul_ps(v, v);
    const __m128 vHigh = _mm_add_ps(_mm_mul_ps(Splat<3>(vPoly), v), Splat<2>(vPoly));
    const __m128 vLow = _mm_add_ps(_mm_mul_ps(Splat<1>(vPoly), v), Splat<0>(vPoly));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vHigh, v2), vLow), vScale);
}

static __forceinline void Strided(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    const float* pEnd = (const float*)((const char*)pDst + nDstStride * nCount);
    while (pDst < pEnd)
    {
        float* pOut = pDst;
        const float* pIn = pSrc;
        for (unsigned long long nOffset = 0; nOffset < sizeof(float) * 3; nOffset += sizeof(float))
        {
            __m128 x = _mm_load1_ps(pIn);
            ++pIn;
            x = Exp2(x);
            _mm_store_ss(pOut, x);
            ++pOut;
        }
        pSrc = (const float*)((const char*)pSrc + nSrcStride);
        pDst = (float*)((char*)pDst + nDstStride);
    }
}

// 0x0000000140EC9190
void sub_0000000140EC9190(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned long long nCount)
{
    if (nDstStride == sizeof(float) * 3)
        sub_0000000140ED3D40(pDst, pSrc, nCount * 3);
    else
        Strided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
