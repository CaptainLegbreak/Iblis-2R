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
    __forceinline Vec4(const Vec4& v) : m_v(v.m_v) {}
    __forceinline Vec4& operator=(const Vec4& v) { m_v = v.m_v; return *this; }
};
static __forceinline Vec4 operator+(const Vec4& a, const Vec4& b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(const Vec4& a, const Vec4& b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(const Vec4& a, const Vec4& b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ToFloat(Vec4 a) { return Vec4(_mm_cvtepi32_ps(_mm_castps_si128(a.m_v))); }
static __forceinline Vec4 operator-(const Vec4& a, const Vec4& b) { return Vec4(_mm_sub_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator^(const Vec4& a, const Vec4& b) { return Vec4(_mm_xor_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ToInt(Vec4 a) { return Vec4(_mm_castsi128_ps(_mm_cvttps_epi32(a.m_v))); }

struct QuickCosine
{
    __forceinline __m128 Apply(__m128 x) const
    {
        const Vec4 vTurn = (const Vec4&)g_0000000141C378E0;
        const Vec4 vQuarter = (const Vec4&)g_00000001415E6780;
        const Vec4 vSign = (const Vec4&)g_00000001415E6C10;
        const Vec4 vMinusOne = (const Vec4&)g_00000001415E6790;
        const Vec4 vAbs = (const Vec4&)g_00000001415E6BF0;
        const Vec4 vMinusFour = (const Vec4&)g_00000001415E67D0;
        const Vec4 vP = (const Vec4&)g_00000001415E67A0;
        const Vec4 f = x * vTurn + vQuarter;
        const Vec4 s = f & vSign;
        const Vec4 fr = f - ToFloat(ToInt(f));
        const Vec4 u = fr ^ s;
        const Vec4 w = (u + u) + vMinusOne;
        const Vec4 t = s ^ w;
        const Vec4 k = t * vMinusFour;
        const Vec4 y = k - (t & vAbs) * k;
        const Vec4 e = (y & vAbs) * y - y;
        return (y + e * vP).m_v;
    }
};

// One number in the lowest place, for the numbers left over.
struct W1
{
    union
    {
        __m128 v;
        float f[4];
    };
    __forceinline W1() {}
    __forceinline W1(__m128 a) : v(a) {}
    __forceinline W1(const W1& a) : v(a.v) {}
};
static __forceinline W1 operator+(W1 a, W1 b) { W1 r; r.v = _mm_add_ss(a.v, b.v); return r; }
static __forceinline W1 operator-(W1 a, W1 b) { W1 r; r.v = _mm_sub_ss(a.v, b.v); return r; }
static __forceinline W1 operator*(W1 a, W1 b) { W1 r; r.v = _mm_mul_ss(a.v, b.v); return r; }
static __forceinline W1 operator&(W1 a, W1 b) { W1 r; r.v = _mm_and_ps(a.v, b.v); return r; }
static __forceinline W1 operator^(W1 a, W1 b) { W1 r; r.v = _mm_xor_ps(a.v, b.v); return r; }
static __forceinline W1 Whole(W1 a) { return W1(_mm_cvtepi32_ps(_mm_cvttps_epi32(a.v))); }
static __forceinline W1 Fraction(W1 a) { return a - Whole(a); }
static __forceinline W1 Magnitude(W1 a, W1 vAbs) { return a & vAbs; }
struct FoldingSs
{
    W1 vQuarter, vSign, vMinusOne;
    __forceinline FoldingSs() : vQuarter(g_00000001415E6780), vSign(g_00000001415E6C10), vMinusOne(g_00000001415E6790) {}
};
struct ShapingSs
{
    W1 vTurn, vAbs, vP, vMinusFour;
    __forceinline ShapingSs() : vTurn(g_0000000141C378E0), vAbs(g_00000001415E6BF0), vP(g_00000001415E67A0), vMinusFour(g_00000001415E67D0) {}
};

struct QuickCosineSs
{
    FoldingSs a;
    ShapingSs b;
    __forceinline __m128 Apply(const W1& x) const
    {
        const W1 f = x * b.vTurn + a.vQuarter;
        const W1 s = f & a.vSign;
        const W1 u = Fraction(f) ^ s;
        const W1 t = s ^ (u + u + a.vMinusOne);
        const W1 k = t * b.vMinusFour;
        const W1 y = k - Magnitude(t, b.vAbs) * k;
        const W1 e = Magnitude(y, b.vAbs) * y - y;
        return (e * b.vP + y).v;
    }
};

// One number in the lowest place.
struct V1
{
    union
    {
        __m128 v;
        float f[4];
    };
    __forceinline V1() {}
    __forceinline V1(__m128 a) : v(a) {}
    __forceinline V1& operator=(const V1& a) { v = a.v; return *this; }
    __forceinline V1& operator+=(V1 a) { v = _mm_add_ss(v, a.v); return *this; }
    __forceinline V1& operator-=(V1 a) { v = _mm_sub_ss(v, a.v); return *this; }
    __forceinline V1& operator*=(V1 a) { v = _mm_mul_ss(v, a.v); return *this; }
    __forceinline V1& operator&=(V1 a) { v = _mm_and_ps(v, a.v); return *this; }
    __forceinline V1& operator^=(V1 a) { v = _mm_xor_ps(v, a.v); return *this; }
};
static __forceinline V1 operator+(V1 a, V1 b) { V1 r(a); r += b; return r; }
static __forceinline V1 operator-(V1 a, V1 b) { V1 r(a); r -= b; return r; }
static __forceinline V1 operator*(V1 a, V1 b) { V1 r(a); r *= b; return r; }
static __forceinline V1 operator&(V1 a, V1 b) { V1 r(a); r &= b; return r; }
static __forceinline V1 operator^(V1 a, V1 b) { V1 r(a); r ^= b; return r; }
static __forceinline V1 Whole(V1 a) { return V1(_mm_cvtepi32_ps(_mm_cvttps_epi32(a.v))); }
static __forceinline V1 Magnitude(V1 a, V1 vAbs) { return a & vAbs; }
static __forceinline V1 Bow(V1 y, V1 vAbs) { return Magnitude(y, vAbs) * y; }

// The same for one number of a strided vector.
struct QuickCosineLane
{
    __forceinline __m128 Apply(V1 x) const
    {
        const V1 vMinusOne = g_00000001415E6790;
        const V1 vMinusFour = g_00000001415E67D0;
        const V1 vTurn = g_0000000141C378E0;
        const V1 vP = g_00000001415E67A0;
        const V1 vQuarter = g_00000001415E6780;
        const V1 vAbs = g_00000001415E6BF0;
        const V1 vSign = g_00000001415E6C10;
        const V1 f = x * vTurn + vQuarter;
        const V1 s = f & vSign;
        V1 u = s ^ (f - Whole(f));
        u = u + u + vMinusOne;
        const V1 t = u ^ s;
        const V1 k = t * vMinusFour;
        const V1 y = k - Magnitude(t, vAbs) * k;
        V1 e = Bow(y, vAbs);
        e = e - y;
        return (e * vP + y).v;
    }
};

template <class Func, class FuncSs, class FuncLane, unsigned int N>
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
            for (unsigned int i = 0; i < N; ++i)
                _mm_store_ss(pTo + i, FuncLane().Apply(_mm_load_ss(pIn + i)));
            pIn = (const float*)((const char*)pIn + nInStride);
            pTo = (float*)((char*)pTo + nOutStride);
        }
    }
}

// A quick, less exact cosine of each number in a stream of 4-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E48050
void sub_0000000140E48050(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<QuickCosine, QuickCosineSs, QuickCosineLane, 4>(pOut, nOutStride, pIn, nInStride, nCount);
}
