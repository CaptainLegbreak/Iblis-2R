#include <emmintrin.h>

extern const __m128 g_00000001415E6770;   // 0x00000001415E6770
extern const __m128 g_00000001415E67C0;   // 0x00000001415E67C0
extern const __m128 g_00000001415E67B0;   // 0x00000001415E67B0
extern const __m128 g_00000001415E6C40;   // 0x00000001415E6C40
extern const __m128 g_00000001415E6C30;   // 0x00000001415E6C30

void sub_0000000140E4F140(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140E4F140

// Two to the power of each lane: clamp, split into floor and fraction, build the exponent bits, cubic in the fraction.
static __forceinline __m128 Exp2(__m128 x)
{
    const __m128 vRange = g_00000001415E6770;
    const __m128 vMax = _mm_shuffle_ps(vRange, vRange, 0x55);
    const __m128 vBias = _mm_shuffle_ps(vRange, vRange, 0xAA);
    const __m128 vMin = _mm_shuffle_ps(vRange, vRange, 0x00);
    x = _mm_max_ps(_mm_min_ps(x, vMax), vMin);
    const __m128 t = _mm_add_ps(_mm_sub_ps(_mm_add_ps(x, g_00000001415E6C30), g_00000001415E6C40), g_00000001415E6C30);
    const __m128 vFloor = _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(x, t), _mm_shuffle_ps(_mm_set_ss(-1.0f), _mm_set_ss(-1.0f), 0)), t);
    x = _mm_sub_ps(x, vFloor);
    const __m128i vExponent = _mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vFloor), _mm_castps_si128(vBias)), 23);
    const __m128 vPoly = g_00000001415E67B0;
    const __m128 x2 = _mm_mul_ps(x, x);
    const __m128 vHigh = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0xFF), x), _mm_shuffle_ps(vPoly, vPoly, 0xAA));
    const __m128 vLow = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0x55), x), _mm_shuffle_ps(vPoly, vPoly, 0x00));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vHigh, x2), vLow), _mm_castsi128_ps(vExponent));
}

static __forceinline __m128 Load(const float* p)
{
    const __m128 x = _mm_mul_ss(_mm_load_ss(p), g_00000001415E67C0);
    return _mm_shuffle_ps(x, x, 0x00);
}

template <unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int n)
{
    if (nOutStride == sizeof(float) * N && nInStride == sizeof(float) * N)
        sub_0000000140E4F140(pOut, pIn, n * N);
    else if (nOutStride == sizeof(float) * N)
        sub_0000000140E4F140(pOut, pIn, n * N);
    else
    {
        float* const pEnd = (float*)((char*)pOut + n * nOutStride);
        while (pOut < pEnd)
        {
            for (unsigned int i = 0; i < N; ++i)
                _mm_store_ss(pOut + i, Exp2(Load(pIn + i)));
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// 0x0000000140E4AC40
void sub_0000000140E4AC40(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<4>(pOut, nOutStride, pIn, nInStride, nCount);
}
