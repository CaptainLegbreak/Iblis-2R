#include <emmintrin.h>
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6760;   // 0x00000001415E6760
extern float g_0000000141F78F58;   // 0x0000000141F78F58
#include <math.h>
// 0x00000001400AFBD0
static __declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
    __forceinline Vec4 XXXX() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x00)); }
    __forceinline Vec4 YYYY() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x55)); }
    __forceinline Vec4 ZZZZ() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xAA)); }
    __forceinline Vec4 WWWW() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xFF)); }
};
static __forceinline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(const Vec4& a, const Vec4& b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(Vec4 a, Vec4 b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator|(Vec4 a, Vec4 b) { return Vec4(_mm_or_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator-(const Vec4& a, const Vec4& b) { return Vec4(_mm_sub_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AndNot(Vec4 a, Vec4 b) { return Vec4(_mm_andnot_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 SquareRoot(Vec4 a) { return Vec4(_mm_sqrt_ps(a.m_v)); }
static __forceinline Vec4 Minimum(Vec4 a, Vec4 b) { return Vec4(_mm_min_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 SignMask(Vec4 a) { return Vec4(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(a.m_v), 31))); }
static __forceinline Vec4 Floats(float f) { return Vec4(_mm_set1_ps(f)); }

struct ArcSine
{
    Vec4 vHalfPi, vOne, vPi, vC, vAbs;
    __forceinline ArcSine() : vHalfPi(Floats(1.57079637f)), vOne(Floats(1.0f)), vPi(Floats(3.14159274f)), vC((const Vec4&)g_00000001415E6760), vAbs((const Vec4&)g_00000001415E6BF0) {}
    __forceinline Vec4 Apply(Vec4 x) const
    {
        const Vec4 a = Minimum(vAbs & x, vOne);
        const Vec4 p = ((vC.WWWW() * a + vC.ZZZZ()) * a + vC.YYYY()) * a + vC.XXXX();
        const Vec4 t = p * SquareRoot(vOne - a);
        const Vec4 vNeg = SignMask(x);
        const Vec4 r = ((vPi - t) & vNeg) | AndNot(vNeg, t);
        return vHalfPi - r;
    }
};

// The square root by its reciprocal's estimate; zero and infinity keep their values.
static __forceinline __m128 FastSqrt(__m128 x)
{
    const __m128 tInf = _mm_and_ps(_mm_cmpeq_ps(_mm_set_ss(g_0000000141F78F58), x), x);
    const __m128 r = _mm_mul_ss(_mm_add_ss(_mm_rsqrt_ss(x), tInf), x);
    return _mm_and_ps(_mm_cmpneq_ps(_mm_setzero_ps(), x), r);
}
struct ArcSineSs
{
    __forceinline __m128 Apply(__m128 x) const
    {
        static const float k[] = { 1.57079601f, -0.212532893f, 0.074773699f, -0.0188235994f };
        const float f = sub_00000001400AFBD0(_mm_cvtss_f32(x));
        const __m128 a = _mm_min_ss(_mm_set_ss(f), _mm_set_ss(1.0f));
        const __m128 r = FastSqrt(_mm_set_ss(1.0f - _mm_cvtss_f32(a)));
        float p = k[3] * _mm_cvtss_f32(a) + k[2];
        p = p * _mm_cvtss_f32(a) + k[1];
        p = p * _mm_cvtss_f32(a) + k[0];
        float t = p * _mm_cvtss_f32(r);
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
        float* const pEnd4 = pOut + nCount * N - 4;
        for (; pOut <= pEnd4; pIn += 4, pOut += 4)
            _mm_store_ps(pOut, Func().Apply(Vec4(_mm_load_ps(pIn))).m_v);
        for (; pOut < pEnd; ++pIn, ++pOut)
            _mm_store_ss(pOut, FuncSs().Apply(_mm_load_ss(pIn)));
    }
    else
    {
        float* const pEnd = (float*)((char*)pOut + nOutStride * nCount);
        while (pOut < pEnd)
        {
            for (unsigned int i = 0; i < N; ++i)
                _mm_store_ss(pOut + i, FuncSs().Apply(_mm_load_ss(pIn + i)));
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// The arcsine of each number in a stream of 3-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E432E0
void sub_0000000140E432E0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<ArcSine, ArcSineSs, 3>(pOut, nOutStride, pIn, nInStride, nCount);
}
