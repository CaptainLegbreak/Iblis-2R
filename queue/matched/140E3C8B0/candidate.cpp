// iblis: std:c++17
#include <emmintrin.h>
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10

// Four numbers, or one in the lowest place (V1), with the arithmetic the tangent needs.
struct V4
{
    __m128 v;
    __forceinline V4() {}
    __forceinline V4(__m128 a) : v(a) {}
};
__forceinline V4 operator+(const V4& a, const V4& b) { return V4(_mm_add_ps(a.v, b.v)); }
__forceinline V4 operator-(const V4& a, const V4& b) { return V4(_mm_sub_ps(a.v, b.v)); }
__forceinline V4 operator*(const V4& a, const V4& b) { return V4(_mm_mul_ps(a.v, b.v)); }
__forceinline V4 operator/(const V4& a, const V4& b) { return V4(_mm_div_ps(a.v, b.v)); }
__forceinline V4 operator&(const V4& a, const V4& b) { return V4(_mm_and_ps(a.v, b.v)); }
__forceinline V4 operator|(const V4& a, const V4& b) { return V4(_mm_or_ps(a.v, b.v)); }
__forceinline V4 operator^(const V4& a, const V4& b) { return V4(_mm_xor_ps(a.v, b.v)); }
__forceinline V4 operator>(const V4& a, const V4& b) { return V4(_mm_cmpgt_ps(a.v, b.v)); }
__forceinline V4 AndNot(const V4& m, const V4& a) { return V4(_mm_andnot_ps(m.v, a.v)); }
__forceinline V4 Select(const V4& m, const V4& a, const V4& b) { return (m & a) | AndNot(m, b); }
__forceinline V4 Whole(const V4& a) { return V4(_mm_cvtepi32_ps(_mm_cvttps_epi32(a.v))); }
struct V1
{
    __m128 v;
    __forceinline V1() {}
    __forceinline V1(__m128 a) : v(a) {}
};
__forceinline V1 operator+(const V1& a, const V1& b) { return V1(_mm_add_ss(a.v, b.v)); }
__forceinline V1 operator-(const V1& a, const V1& b) { return V1(_mm_sub_ss(a.v, b.v)); }
__forceinline V1 operator*(const V1& a, const V1& b) { return V1(_mm_mul_ss(a.v, b.v)); }
__forceinline V1 operator/(const V1& a, const V1& b) { return V1(_mm_div_ss(a.v, b.v)); }
__forceinline V1 operator&(const V1& a, const V1& b) { return V1(_mm_and_ps(a.v, b.v)); }
__forceinline V1 operator|(const V1& a, const V1& b) { return V1(_mm_or_ps(a.v, b.v)); }
__forceinline V1 operator^(const V1& a, const V1& b) { return V1(_mm_xor_ps(a.v, b.v)); }
__forceinline V1 operator>(const V1& a, const V1& b) { return V1(_mm_cmpgt_ss(a.v, b.v)); }
__forceinline V1 AndNot(const V1& m, const V1& a) { return V1(_mm_andnot_ps(m.v, a.v)); }
__forceinline V1 Select(const V1& m, const V1& a, const V1& b) { return (m & a) | AndNot(m, b); }
__forceinline V1 Whole(const V1& a) { return V1(_mm_cvtepi32_ps(_mm_cvttps_epi32(a.v))); }
struct Tan
{
    V4 kPi, kHalfPi, kQuarterPi, kOne, kA, kB, kC, kInvPi;
    __forceinline Tan() : kPi(_mm_set1_ps(3.14159274f)), kHalfPi(_mm_set1_ps(1.57079637f)), kQuarterPi(_mm_set1_ps(0.785398185f)), kOne(_mm_set1_ps(1.0f)), kA(_mm_set1_ps(0.336072147f)), kB(_mm_set1_ps(0.11261037f)), kC(_mm_set1_ps(0.098352097f)), kInvPi(_mm_set1_ps(0.318309873f)) {}
    __forceinline __m128 Apply(__m128 x0) const
    {
        const V4 tSign(g_00000001415E6C10);
        const V4 y = V4(x0) - kPi * Whole(V4(x0) * kInvPi);
        const V4 s0 = (y > kHalfPi) & tSign;
        const V4 m0 = AndNot(tSign, y) > kHalfPi;
        const V4 z = y + ((s0 | kPi) & m0);
        const V4 s = (z > kQuarterPi) & tSign;
        const V4 m = AndNot(tSign, z) > kQuarterPi;
        const V4 w = z + ((s | kQuarterPi) & m);
        const V4 x2 = w * w;
        const V4 t = (((kC * x2 + kB) * x2 + kA) * x2 + kOne) * w;
        return Select(m, (t - (s ^ kOne)) / ((t ^ s) + kOne), t).v;
    }
};
struct TanSs
{
    V1 kPi, kHalfPi, kQuarterPi, kOne, kA, kB, kC, kInvPi;
    __forceinline TanSs() : kPi(_mm_setr_ps(3.14159274f, 0.318309873f, 1.57079637f, 0.785398185f)), kHalfPi(_mm_set1_ps(1.57079637f)), kQuarterPi(_mm_set1_ps(0.785398185f)), kOne(_mm_set_ss(1.0f)), kA(_mm_set_ss(0.336072147f)), kB(_mm_set_ss(0.11261037f)), kC(_mm_set_ss(0.098352097f)), kInvPi(_mm_set1_ps(0.318309873f)) {}
    __forceinline __m128 Apply(__m128 x0) const
    {
        const V1 tSign(g_00000001415E6C10);
        const V1 x(x0);
        const V1 y = x - kPi * Whole(x * kInvPi);
        const V1 s0 = (y > kHalfPi) & tSign;
        const V1 m0 = AndNot(tSign, y) > kHalfPi;
        const V1 z = y + ((s0 | kPi) & m0);
        const V1 s = (z > kQuarterPi) & tSign;
        const V1 m = AndNot(tSign, z) > kQuarterPi;
        const V1 w = z + ((s | kQuarterPi) & m);
        const V1 x2 = w * w;
        const V1 t = (((kC * x2 + kB) * x2 + kA) * x2 + kOne) * w;
        return Select(m, (t - (s ^ kOne)) / ((t ^ s) + kOne), t).v;
    }
};

// The same for one number of a strided vector, with its constants in two groups.
struct Angles
{
    __m128 kPi, kHalfPi, kQuarterPi;
    __forceinline Angles(__m128 a, __m128 b, __m128 c) : kPi(a), kHalfPi(b), kQuarterPi(c) {}
};

struct Coeffs
{
    __m128 kA, kB, kC, kInvPi;
    __forceinline Coeffs(__m128 a, __m128 b, __m128 c, __m128 d) : kA(a), kB(b), kC(c), kInvPi(d) {}
};

struct TanLane
{
    __forceinline __m128 Apply(__m128 x0) const
    {
        const __m128 tSign = g_00000001415E6C10;
        const Angles a(_mm_setr_ps(3.14159274f, 0.318309873f, 1.57079637f, 0.785398185f), _mm_set1_ps(1.57079637f), _mm_set1_ps(0.785398185f));
        const __m128 kOne = _mm_set_ss(1.0f);
        const Coeffs c(_mm_set_ss(0.336072147f), _mm_set_ss(0.11261037f), _mm_set_ss(0.098352097f), _mm_set1_ps(0.318309873f));

        const __m128 tN = _mm_cvtepi32_ps(_mm_cvttps_epi32(_mm_mul_ss(x0, c.kInvPi)));
        const V1 y(_mm_sub_ss(x0, _mm_mul_ss(a.kPi, tN)));
        const V1 s0(_mm_and_ps(_mm_cmpgt_ss(y.v, a.kHalfPi), tSign));
        const V1 m0(_mm_cmpgt_ss(_mm_andnot_ps(tSign, y.v), a.kHalfPi));
        const V1 z(_mm_add_ss(y.v, _mm_and_ps(_mm_or_ps(s0.v, a.kPi), m0.v)));
        const V1 s(_mm_and_ps(_mm_cmpgt_ss(z.v, a.kQuarterPi), tSign));
        const V1 m(_mm_cmpgt_ss(_mm_andnot_ps(tSign, z.v), a.kQuarterPi));
        const V1 w(_mm_add_ss(z.v, _mm_and_ps(_mm_or_ps(a.kQuarterPi, s.v), m.v)));

        const V1 x2(_mm_mul_ss(w.v, w.v));
        const V1 t(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(c.kC, x2.v), c.kB), x2.v), c.kA), x2.v), kOne), w.v));
        const V1 r(_mm_div_ss(_mm_sub_ss(t.v, _mm_xor_ps(s.v, kOne)), _mm_add_ss(_mm_xor_ps(t.v, s.v), kOne)));
        return Select(m, r, t).v;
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
                x = TanLane().Apply(x);
                _mm_store_ss(q, x);
                ++q;
            }
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// The tangent, with one more term than the quick form, of each component of a stream of 2-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E3C8B0
void sub_0000000140E3C8B0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Tan, TanSs, 2>(pOut, nOutStride, pIn, nInStride, nCount);
}
