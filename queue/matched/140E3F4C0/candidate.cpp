#include <emmintrin.h>

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
};
static __forceinline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(Vec4 a, Vec4 b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(Vec4 a, Vec4 b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator|(Vec4 a, Vec4 b) { return Vec4(_mm_or_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AddInt(Vec4 a, Vec4 b) { return Vec4(_mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 SubInt(Vec4 a, Vec4 b) { return Vec4(_mm_castsi128_ps(_mm_sub_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 ToFloat(Vec4 a) { return Vec4(_mm_cvtepi32_ps(_mm_castps_si128(a.m_v))); }
static __forceinline Vec4 Ints(int n) { return Vec4(_mm_castsi128_ps(_mm_set1_epi32(n))); }
static __forceinline Vec4 operator-(Vec4 a, Vec4 b) { return Vec4(_mm_sub_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ShiftRight(const Vec4& a, int n) { return Vec4(_mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(a.m_v), n))); }
static __forceinline Vec4 Floats(float f) { return Vec4(_mm_set1_ps(f)); }

struct Ln
{
    Vec4 vLn2, vMask, vOneBits, vExp, vBias, vC0, vC1, vC2, vC3;
    __forceinline Ln() : vLn2(Floats(0.693147182f)), vMask(Ints(0x007FFFFF)), vOneBits(Ints(0x3F800000)), vExp(Ints(0x000000FF)), vBias(Ints(127)), vC0(Floats(-0.0821307153f)), vC1(Floats(0.321188986f)), vC2(Floats(-0.677784026f)), vC3(Floats(1.43872571f)) {}
    __forceinline Vec4 Apply(Vec4 x) const
    {
        const Vec4 m = (vOneBits | (x & vMask)) - Floats(1.0f);
        const Vec4 e = ToFloat(SubInt(ShiftRight(x, 23) & vExp, vBias));
        const Vec4 r = (m * (m * (m * vC0 + vC1) + vC2) + vC3) * m + e;
        return vLn2 * r;
    }
};

struct LnSs
{
    __forceinline float Apply(float x) const
    {
        const __m128 k0 = _mm_set_ss(-0.0821307153f);
        const __m128 k1 = _mm_set_ss(0.321188986f);
        const __m128 kOne = _mm_set_ss(1.0f);
        const __m128 k2 = _mm_set_ss(-0.677784026f);
        const __m128 k3 = _mm_set_ss(1.43872571f);
        const int i = _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(x)));
        const __m128 e = _mm_set_ss((float)((unsigned char)(i >> 23) - 127));
        const __m128 m = _mm_sub_ss(_mm_castsi128_ps(_mm_cvtsi32_si128((i & 0x007FFFFF) | 0x3F800000)), kOne);
        return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(0.693147182f), _mm_add_ss(e, _mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(k0, m), k1), m), k2), m), k3), m))));
    }
};

template <class Func, class FuncSs, unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == nInStride && nOutStride == N * sizeof(float))
    {
        float* const pEnd = pOut + nCount * N;
        float* const pEnd4 = pOut + nCount * N - 4;
        while (pOut <= pEnd4)
        {
            _mm_store_ps(pOut, Func().Apply(Vec4(_mm_load_ps(pIn))).m_v);
            pOut += 4;
            pIn += 4;
        }
        for (; pOut < pEnd; ++pOut, ++pIn)
            *(pOut) = FuncSs().Apply(*(pIn));
    }
    else
    {
        float* const pEnd = (float*)((char*)pOut + nOutStride * nCount);
        while (pOut < pEnd)
        {
            const float* p = pIn;
            float* q = pOut;
            for (unsigned int i = 0; i < N; ++i)
            {
                *(q) = FuncSs().Apply(*(p));
                ++p; ++q;
            }
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// 0x0000000140E3F4C0
void sub_0000000140E3F4C0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Ln, LnSs, 2>(pOut, nOutStride, pIn, nInStride, nCount);
}
