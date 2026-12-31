#include <emmintrin.h>
extern const __m128 g_0000000141C378E0;   // 0x0000000141C378E0
extern const __m128 g_00000001415E6780;   // 0x00000001415E6780
extern const __m128 g_00000001415E6790;   // 0x00000001415E6790
extern const __m128 g_00000001415E67A0;   // 0x00000001415E67A0
extern const __m128 g_00000001415E67D0;   // 0x00000001415E67D0
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
};
static __forceinline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(const Vec4& a, const Vec4& b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(Vec4 a, Vec4 b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ToFloat(const Vec4& a) { return Vec4(_mm_cvtepi32_ps(_mm_castps_si128(a.m_v))); }
static __forceinline Vec4 operator-(Vec4 a, Vec4 b) { return Vec4(_mm_sub_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator^(const Vec4& a, const Vec4& b) { return Vec4(_mm_xor_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ToInt(Vec4 a) { return Vec4(_mm_castsi128_ps(_mm_cvttps_epi32(a.m_v))); }

struct QuickCosine
{
    __forceinline __m128 Apply(__m128 x) const
    {
        const Vec4 vAbs = (const Vec4&)g_00000001415E6BF0;
        const Vec4 vSign = (const Vec4&)g_00000001415E6C10;
        const Vec4 vMinusOne = (const Vec4&)g_00000001415E6790;
        const Vec4 vP = (const Vec4&)g_00000001415E67A0;
        const Vec4 vQuarter = (const Vec4&)g_00000001415E6780;
        const Vec4 vMinusFour = (const Vec4&)g_00000001415E67D0;
        const Vec4 vTurn = (const Vec4&)g_0000000141C378E0;
        const Vec4 f = x * vTurn + vQuarter;
        const Vec4 s = f & vSign;
        const Vec4 fr = f - ToFloat(ToInt(f));
        const Vec4 u = fr ^ s;
        const Vec4 w = (u + u) + vMinusOne;
        const Vec4 t = w ^ s;
        const Vec4 k = t * vMinusFour;
        const Vec4 y = k - (t & vAbs) * k;
        const Vec4 e = (y & vAbs) * y - y;
        return (e * vP + y).m_v;
    }
};

struct QuickCosineSs
{
    __forceinline __m128 Apply(__m128 x) const
    {
        const __m128 sTurn = g_0000000141C378E0;
        const __m128 sQuarter = g_00000001415E6780;
        const __m128 sSign = g_00000001415E6C10;
        const __m128 sMinusOne = g_00000001415E6790;
        const __m128 sAbs = g_00000001415E6BF0;
        const __m128 sMinusFour = g_00000001415E67D0;
        const __m128 sP = g_00000001415E67A0;
        const __m128 f = _mm_add_ss(_mm_mul_ss(x, sTurn), sQuarter);
        const __m128 s = _mm_and_ps(f, sSign);
        const __m128 fr = _mm_sub_ss(f, _mm_cvtepi32_ps(_mm_cvttps_epi32(f)));
        const __m128 u = _mm_xor_ps(fr, s);
        const __m128 w = _mm_add_ss(_mm_add_ss(u, u), sMinusOne);
        const __m128 t = _mm_xor_ps(w, s);
        const __m128 k = _mm_mul_ss(t, sMinusFour);
        const __m128 y = _mm_sub_ss(k, _mm_mul_ss(_mm_and_ps(t, sAbs), k));
        const __m128 e = _mm_sub_ss(_mm_mul_ss(_mm_and_ps(y, sAbs), y), y);
        return _mm_add_ss(_mm_mul_ss(e, sP), y);
    }
};

// One number in the lowest place.
struct V1
{
    __m128 v;
    __forceinline V1() {}
    __forceinline V1(__m128 a) : v(a) {}
};
static __forceinline V1 operator+(V1 a, V1 b) { return V1(_mm_add_ss(a.v, b.v)); }
static __forceinline V1 operator-(V1 a, V1 b) { return V1(_mm_sub_ss(a.v, b.v)); }
static __forceinline V1 operator*(V1 a, V1 b) { return V1(_mm_mul_ss(a.v, b.v)); }
static __forceinline V1 operator&(V1 a, V1 b) { return V1(_mm_and_ps(a.v, b.v)); }
static __forceinline V1 operator^(V1 a, V1 b) { return V1(_mm_xor_ps(a.v, b.v)); }
static __forceinline V1 Whole(V1 a) { return V1(_mm_cvtepi32_ps(_mm_cvttps_epi32(a.v))); }

// The same for one number of a strided vector.
struct QuickCosineLane
{
    __forceinline __m128 Apply(__m128 x0) const
    {
        const V1 x(x0);
        const V1 vMinusFour = g_00000001415E67D0;
        const V1 vQuarter = g_00000001415E6780;
        const V1 vTurn = g_0000000141C378E0;
        const V1 vP = g_00000001415E67A0;
        const V1 vSign = g_00000001415E6C10;
        const V1 vMinusOne = g_00000001415E6790;
        const V1 vAbs = g_00000001415E6BF0;
        const V1 f = x * vTurn + vQuarter;
        const V1 s = vSign & f;
        const V1 u = (f - Whole(f)) ^ s;
        const V1 t = s ^ (u + u + vMinusOne);
        const V1 k = t * vMinusFour;
        const V1 y = k - (vAbs & t) * k;
        const V1 e = (vAbs & y) * y - y;
        return (e * vP + y).v;
    }
};

template <class Func, class FuncSs, class FuncLane, unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == nInStride && nOutStride == N * sizeof(float))
    {
        float* const pEnd4 = pOut + nCount * N - 4;
        for (; pOut <= pEnd4; pOut += 4, pIn += 4)
            _mm_store_ps(pOut, Func().Apply(_mm_load_ps(pIn)));
        for (; pOut < pEnd4 + 4; ++pIn, ++pOut)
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
                _mm_store_ss(q, FuncLane().Apply(x));
                ++q;
            }
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// A quick, less exact cosine of each number in a stream of 3-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E42390
void sub_0000000140E42390(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<QuickCosine, QuickCosineSs, QuickCosineLane, 3>(pOut, nOutStride, pIn, nInStride, nCount);
}
