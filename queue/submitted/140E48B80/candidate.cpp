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

struct AsinK1
{
    __m128 kHalfPi, kOne, kC4;
    __forceinline AsinK1(__m128 t0, __m128 t1, __m128 t2) : kHalfPi(t0), kOne(t1), kC4(t2) {}
};

static __forceinline __m128 MAdd(__m128 m, __m128 x, __m128 c) { return _mm_add_ps(_mm_mul_ps(m, x), c); }
struct Asin
{
    __forceinline __m128 Apply(__m128 x) const
    {
        static const float k[] = { 1.57079637f, 1.0f, 0.0194674674f, -0.00436013239f, 3.14159274f };
        const AsinK1 c1(Splat(k[0]), Splat(k[1]), Splat(k[2]));
        const __m128 kPi = Splat(3.14159274f);
        const __m128 c = g_00000001415E67E0;
        const __m128 a = _mm_min_ps(_mm_and_ps(x, g_00000001415E6BF0), c1.kOne);
        const __m128 tNeg = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(x), 31));
        __m128 t = MAdd(_mm_min_ps(_mm_and_ps(x, g_00000001415E6BF0), c1.kOne), Splat(k[3]), c1.kC4);
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0xFF));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0xAA));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0x55));
        t = MAdd(t, a, _mm_shuffle_ps(c, c, 0));
        t = _mm_mul_ps(_mm_sqrt_ps(_mm_sub_ps(c1.kOne, a)), t);
        t = _mm_or_ps(_mm_and_ps(_mm_sub_ps(kPi, t), tNeg), _mm_andnot_ps(tNeg, t));
        return _mm_sub_ps(c1.kHalfPi, t);
    }
};

// One register, or its four numbers.
union Lanes
{
    __m128 q;
    float v[4];
};
struct AsinSs
{
    __forceinline __m128 Apply(__m128 x) const
    {
        static const float k[] = { -0.214532927f, 0.087973088f, -0.0451302677f, 0.0194674674f, -0.00436013239f };
        const float f = sub_00000001400AFBD0(_mm_cvtss_f32(x));
        const __m128 a = _mm_min_ss(_mm_set_ss(f), _mm_set_ss(1.0f));
        const __m128 r = _mm_sqrt_ss(_mm_set_ss(1.0f - _mm_cvtss_f32(a)));
        const float fa = _mm_cvtss_f32(a);
        Lanes tPoly;
        tPoly.v[0] = k[4] * fa + k[3];
        float& p = tPoly.v[0];
        p = p * fa + k[2];
        p = p * fa + k[1];
        p = p * fa + k[0];
        p = p * fa + 1.57079637f;
        Lanes tLanes;
        tLanes.v[0] = p * _mm_cvtss_f32(r);
        float& t = tLanes.v[0];
        if (!_mm_ucomige_ss(x, _mm_set_ss(0.0f)))
            t = 3.14159274f - t;
        return _mm_sub_ss(_mm_set_ss(1.57079637f), _mm_set_ss(t));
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
        while (pTo < pEnd)
        {
            const float* p = pIn;
            float* q = pTo;
            for (unsigned int i = 0; i < N; ++i, ++p, ++q)
                _mm_store_ss(q, FuncSs().Apply(_mm_load_ss(p)));
            pIn = (const float*)((const char*)pIn + nInStride);
            pTo = (float*)((char*)pTo + nOutStride);
        }
    }
}

// The arcsine of each component of a stream of 4-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E48B80
void sub_0000000140E48B80(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Asin, AsinSs, 4>(pOut, nOutStride, pIn, nInStride, nCount);
}
