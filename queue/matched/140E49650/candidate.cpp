// iblis: std:c++17
#include <emmintrin.h>
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E67E0;   // 0x00000001415E67E0
#include <math.h>
// 0x00000001400AFBD0
static __declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
static __forceinline __m128 Splat(float f) { const __m128 t = _mm_set_ss(f); return _mm_shuffle_ps(t, t, 0); }

static __forceinline __m128 MAdd(__m128 m, __m128 x, __m128 c) { return _mm_add_ps(_mm_mul_ps(m, x), c); }
static __forceinline __m128 Select(__m128 tMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(tMask, a), _mm_andnot_ps(tMask, b)); }

struct AcosK
{
    __m128 kPi, kC4;
    __forceinline AcosK(__m128 t0, __m128 t1) : kPi(t0), kC4(t1) {}
};

struct Acos
{
    __forceinline __m128 Apply(__m128 x) const
    {
        static const float k[] = { 1.0f, 0.0194674674f, -0.00436013239f };
        const __m128 kOne = Splat(k[0]);
        const AcosK c1(Splat(3.14159274f), Splat(k[1]));
        const __m128 kC5 = Splat(k[2]);
        const __m128 c = g_00000001415E67E0;
        const __m128 a = _mm_min_ps(_mm_and_ps(x, g_00000001415E6BF0), kOne);
        const __m128 tNeg = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(x), 31));
        __m128 t = MAdd(_mm_min_ps(_mm_and_ps(x, g_00000001415E6BF0), kOne), kC5, c1.kC4);
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0xFF));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0xAA));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0x55));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0));
        t = _mm_mul_ps(t, _mm_sqrt_ps(_mm_sub_ps(kOne, a)));
        return _mm_or_ps(_mm_and_ps(_mm_sub_ps(c1.kPi, t), tNeg), _mm_andnot_ps(tNeg, t));
    }
};

// One register, or its four numbers.
union Lanes
{
    __m128 q;
    float v[4];
};
struct AcosSs
{
    __forceinline __m128 Apply(__m128 x) const
    {
        static const float k[] = { 1.57079637f, -0.214532927f, 0.087973088f, -0.0451302677f, 0.0194674674f, -0.00436013239f };
        const float f = sub_00000001400AFBD0(_mm_cvtss_f32(x));
        const __m128 a = _mm_min_ss(_mm_set_ss(f), _mm_set_ss(1.0f));
        const __m128 r = _mm_sqrt_ss(_mm_set_ss(1.0f - _mm_cvtss_f32(a)));
        float p = k[5] * _mm_cvtss_f32(a) + k[4];
        p = p * _mm_cvtss_f32(a) + k[3];
        p = p * _mm_cvtss_f32(a) + k[2];
        p = p * _mm_cvtss_f32(a) + k[1];
        p = p * _mm_cvtss_f32(a) + k[0];
        Lanes tLanes;
        tLanes.v[0] = p * _mm_cvtss_f32(r);
        float& t = tLanes.v[0];
        if (!_mm_ucomige_ss(x, _mm_set_ss(0.0f)))
            t = 3.14159274f - t;
        return _mm_set_ss(t);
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
        float* pTo = pOut;
        const float* pFrom = pIn;
        while (pTo < pEnd)
        {
            float* q = pTo;
            const float* p = pFrom;
            for (unsigned int i = 0; i < N; ++i, ++p, ++q)
                _mm_store_ss(q, FuncSs().Apply(_mm_load_ss(p)));
            pFrom = (const float*)((const char*)pFrom + nInStride);
            pTo = (float*)((char*)pTo + nOutStride);
        }
    }
}


// 0x0000000140E49650
void sub_0000000140E49650(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Acos, AcosSs, 4>(pOut, nOutStride, pIn, nInStride, nCount);
}
