// iblis: std:c++17
#include <emmintrin.h>
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10

static __forceinline __m128 Select(__m128 tMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(tMask, a), _mm_andnot_ps(tMask, b)); }

struct Tan
{
    __m128 kPi, kHalfPi, kQuarterPi, kOne, kA, kB, kInvPi;
    __forceinline Tan() : kPi(_mm_set1_ps(3.14159274f)), kHalfPi(_mm_set1_ps(1.57079637f)), kQuarterPi(_mm_set1_ps(0.785398185f)), kOne(_mm_set1_ps(1.0f)), kA(_mm_set1_ps(0.314013213f)), kB(_mm_set1_ps(0.209039479f)), kInvPi(_mm_set1_ps(0.318309873f)) {}
    __forceinline __m128 Apply(__m128 x0) const
    {
        const __m128 tSign = g_00000001415E6C10;
        const __m128 tN = _mm_cvtepi32_ps(_mm_cvttps_epi32(_mm_mul_ps(x0, kInvPi)));

        const __m128 y = _mm_sub_ps(x0, _mm_mul_ps(kPi, tN));

        const __m128 s0 = _mm_and_ps(_mm_cmpgt_ps(y, kHalfPi), tSign);
        const __m128 m0 = _mm_cmpgt_ps(_mm_andnot_ps(tSign, y), kHalfPi);
        const __m128 z = _mm_add_ps(y, _mm_and_ps(_mm_or_ps(s0, kPi), m0));
        const __m128 s = _mm_and_ps(_mm_cmpgt_ps(z, kQuarterPi), tSign);
        const __m128 m = _mm_cmpgt_ps(_mm_andnot_ps(tSign, z), kQuarterPi);
        const __m128 w = _mm_add_ps(z, _mm_and_ps(_mm_or_ps(kQuarterPi, s), m));
        const __m128 x2 = _mm_mul_ps(w, w);
        const __m128 t = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(kB, x2), kA), x2), kOne), w);
        const __m128 r = _mm_div_ps(_mm_sub_ps(t, _mm_xor_ps(s, kOne)), _mm_add_ps(_mm_xor_ps(t, s), kOne));
        return Select(m, r, t);
    }
};
struct Angles
{
    __m128 kPi, kHalfPi, kQuarterPi;
    __forceinline Angles(__m128 a, __m128 b, __m128 c) : kPi(a), kHalfPi(b), kQuarterPi(c) {}
};

struct Coeffs
{
    __m128 kA, kB, kInvPi;
    __forceinline Coeffs(__m128 a, __m128 b, __m128 c) : kA(a), kB(b), kInvPi(c) {}
};

struct TanSs
{
    __forceinline __m128 Apply(__m128 x0) const
    {
        const __m128 tSign = g_00000001415E6C10;
        const Angles a(_mm_setr_ps(3.14159274f, 0.318309873f, 1.57079637f, 0.785398185f), _mm_set1_ps(1.57079637f), _mm_set1_ps(0.785398185f));
        const __m128 kOne = _mm_set_ss(1.0f);
        const Coeffs c(_mm_set_ss(0.314013213f), _mm_set_ss(0.209039479f), _mm_set1_ps(0.318309873f));

        const __m128 tN = _mm_cvtepi32_ps(_mm_cvttps_epi32(_mm_mul_ss(x0, c.kInvPi)));
        const __m128 y = _mm_sub_ss(x0, _mm_mul_ss(a.kPi, tN));
        const __m128 s0 = _mm_and_ps(_mm_cmpgt_ss(y, a.kHalfPi), tSign);
        const __m128 m0 = _mm_cmpgt_ss(_mm_andnot_ps(tSign, y), a.kHalfPi);
        const __m128 z = _mm_add_ss(y, _mm_and_ps(_mm_or_ps(s0, a.kPi), m0));
        const __m128 s = _mm_and_ps(_mm_cmpgt_ss(z, a.kQuarterPi), tSign);
        const __m128 m = _mm_cmpgt_ss(_mm_andnot_ps(tSign, z), a.kQuarterPi);
        const __m128 w = _mm_add_ss(z, _mm_and_ps(_mm_or_ps(a.kQuarterPi, s), m));

        const __m128 x2 = _mm_mul_ss(w, w);
        const __m128 t = _mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(c.kB, x2), c.kA), x2), kOne), w);
        const __m128 r = _mm_div_ss(_mm_sub_ss(t, _mm_xor_ps(s, kOne)), _mm_add_ss(_mm_xor_ps(t, s), kOne));
        return Select(m, r, t);
    }
};

template <class Func, class FuncSs, unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == nInStride && nOutStride == N * sizeof(float))
    {
        float* const pEnd = pOut + nCount * N;
        float* const pEnd4 = pEnd - 4;
        for (; pOut <= pEnd4; pOut += 4, pIn += 4)
            _mm_store_ps(pOut, Func().Apply(_mm_load_ps(pIn)));
        for (; pOut < pEnd; ++pOut, ++pIn)
            _mm_store_ss(pOut, FuncSs().Apply(_mm_load_ss(pIn)));
    }
    else
    {
        float* const pEnd = (float*)((char*)pOut + nOutStride * nCount);
        while (pOut < pEnd)
        {
            float* q = pOut;
            const float* p = pIn;
            for (unsigned long long nOffset = 0; nOffset < sizeof(float) * N; nOffset += sizeof(float))
            {
                __m128 x = _mm_load_ss(p);
                ++p;
                x = FuncSs().Apply(x);
                _mm_store_ss(q, x);
                ++q;
            }
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// The tangent of each component of a stream of 2-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E3CD20
void sub_0000000140E3CD20(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Tan, TanSs, 2>(pOut, nOutStride, pIn, nInStride, nCount);
}
