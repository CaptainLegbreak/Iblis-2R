#include <emmintrin.h>

extern const __m128 g_00000001415E6770;   // 0x00000001415E6770
extern const __m128 g_00000001415E67C0;   // 0x00000001415E67C0
extern const __m128 g_00000001415E67B0;   // 0x00000001415E67B0
extern const __m128 g_00000001415E6C40;   // 0x00000001415E6C40
extern const __m128 g_00000001415E6C30;   // 0x00000001415E6C30

void sub_0000000140E4F140(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140E4F140

struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
    __forceinline Vec4(const Vec4& v) : m_v(v.m_v) {}
    __forceinline Vec4& operator=(const Vec4& v) { m_v = v.m_v; return *this; }
    __forceinline Vec4 XXXX() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x00)); }
    __forceinline Vec4 YYYY() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x55)); }
    __forceinline Vec4 ZZZZ() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xAA)); }
    __forceinline Vec4 WWWW() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xFF)); }
};
static __forceinline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator-(Vec4 a, Vec4 b) { return Vec4(_mm_sub_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(Vec4 a, Vec4 b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(Vec4 a, Vec4 b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator<(Vec4 a, Vec4 b) { return Vec4(_mm_cmplt_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 Min(Vec4 a, Vec4 b) { return Vec4(_mm_min_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 Max(Vec4 a, Vec4 b) { return Vec4(_mm_max_ps(a.m_v, b.m_v)); }

struct Vec4i
{
    __m128i m_v;
    __forceinline Vec4i(__m128i v) : m_v(v) {}
    __forceinline Vec4i(Vec4 v) : m_v(_mm_castps_si128(v.m_v)) {}
    __forceinline Vec4 AsVec4() const { return Vec4(_mm_castsi128_ps(m_v)); }
};
static __forceinline Vec4i operator+(Vec4i a, Vec4i b) { return Vec4i(_mm_add_epi32(a.m_v, b.m_v)); }
static __forceinline Vec4i operator<<(Vec4i a, int n) { return Vec4i(_mm_slli_epi32(a.m_v, n)); }
static __forceinline Vec4i Trunc(Vec4 a) { return Vec4i(_mm_cvttps_epi32(a.m_v)); }

// Two to the power of each lane: clamp, split into floor and fraction, build the exponent bits, cubic in the fraction.
static __forceinline Vec4 Exp2(Vec4 v)
{
    const Vec4 vRange = g_00000001415E6770;
    const Vec4 vMax = vRange.YYYY();
    const Vec4 vBias = vRange.ZZZZ();
    const Vec4 vMin = vRange.XXXX();
    Vec4 x = Max(Min(v, vMax), vMin);
    const Vec4 t = x + g_00000001415E6C30 - g_00000001415E6C40 + g_00000001415E6C30;
    const Vec4 vFloor = ((x < t) & Vec4(_mm_shuffle_ps(_mm_set_ss(-1.0f), _mm_set_ss(-1.0f), 0))) + t;
    x = x - vFloor;
    const __m128i vExponent = _mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vFloor.m_v), _mm_castps_si128(vBias.m_v)), 23);
    const Vec4 vPoly = g_00000001415E67B0;
    const Vec4 x2 = x * x;
    const Vec4 vHigh = vPoly.WWWW() * x + vPoly.ZZZZ();
    const Vec4 vLow = vPoly.YYYY() * x + vPoly.XXXX();
    return (vHigh * x2 + vLow) * Vec4(_mm_castsi128_ps(vExponent));
}

static __forceinline __m128 Load(const float* p)
{
    const __m128 x = _mm_mul_ss(_mm_load_ss(p), g_00000001415E67C0);
    return _mm_shuffle_ps(x, x, 0x00);
}

template <unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int n)
{
    if (nOutStride == N * sizeof(float) && nInStride == N * sizeof(float))
        sub_0000000140E4F140(pOut, pIn, n * N);
    else if (nOutStride == N * sizeof(float))
        sub_0000000140E4F140(pOut, pIn, n * N);
    else
    {
        float* const pEnd = (float*)((char*)pOut + n * nOutStride);
        while (pOut < pEnd)
        {
            for (unsigned int i = 0; i < N; ++i)
                _mm_store_ss(pOut + i, Exp2(Load(pIn + i)).m_v);
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// 0x0000000140E39CE0
void sub_0000000140E39CE0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<1>(pOut, nOutStride, pIn, nInStride, nCount);
}
