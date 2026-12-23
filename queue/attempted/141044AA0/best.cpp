#include <emmintrin.h>

extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90
extern const __m128 g_0000000141D382D0;   // 0x0000000141D382D0

struct Mask4_141044AA0
{
    unsigned int a[4];
};
struct F4
{
    __m128 v;
};
#define P const F4&
inline F4 Make(__m128 v) { F4 t; t.v = v; return t; }
inline F4 Splat(float f) { return Make(_mm_set1_ps(f)); }
inline F4 Load(const __m128& t) { return Make(_mm_loadu_ps(reinterpret_cast<const float*>(&t))); }
inline void Store(__m128* p, P v) { _mm_storeu_ps(reinterpret_cast<float*>(p), v.v); }
inline F4 operator+(P a, P b) { return Make(_mm_add_ps(a.v, b.v)); }
inline F4 operator-(P a, P b) { return Make(_mm_sub_ps(a.v, b.v)); }
inline F4 operator*(P a, P b) { return Make(_mm_mul_ps(a.v, b.v)); }
inline F4 operator&(P a, P b) { return Make(_mm_and_ps(a.v, b.v)); }
inline F4 operator|(P a, P b) { return Make(_mm_or_ps(a.v, b.v)); }
inline F4 operator^(P a, P b) { return Make(_mm_xor_ps(a.v, b.v)); }
inline F4 operator!=(P a, P b) { return Make(_mm_cmpneq_ps(a.v, b.v)); }
union U4
{
    __m128i n;
    F4 f;
};
inline F4 Ones() { U4 t; t.n = _mm_set1_epi32(-1); return t.f; }
inline F4 operator~(P a) { return a ^ Ones(); }
inline F4 Sqrt(P a) { return Make(_mm_sqrt_ps(a.v)); }
inline F4 Negative(P a) { return Make(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(a.v), 31))); }
// One over a, refined once; a zero stays as the estimate gives it.
inline F4 Reciprocal(P a)
{
    const F4 tZero = Make(_mm_setzero_ps());
    const F4 t = Make(_mm_rcp_ps(a.v));
    return (t + t) - (((a != tZero) & (t != tZero)) & ((a * t) * t));
}
inline F4 IsFinite(P a) { const F4 k = Make(g_00000001416CEA90); return (a & k) != k; }

// Where four cubic curves, given by their ends and the slopes there, turn: up to two places each, and which are real.
// 0x0000000141044AA0
Mask4_141044AA0 sub_0000000141044AA0(const __m128& tStart, const __m128& tStartSlope, const __m128& tEnd, const __m128& tEndSlope, __m128* pFirst, __m128* pSecond)
{
    const F4 tOnes = Ones();
    const F4 c = Load(tStartSlope);
    const F4 d = Load(tEndSlope);
    const F4 t = Load(tStart) * Splat(6.0f) - Load(tEnd) * Splat(6.0f) + Splat(3.0f) * c + (d + d);
    const F4 a = t + d;
    const F4 b = t + c;
    const F4 tInverseA = Reciprocal(a + a);
    const F4 tInverseB = Reciprocal(b);
    const F4 tCurved = IsFinite(tInverseA);
    const F4 tLinear = IsFinite(tInverseB) & (tCurved ^ tOnes);
    const F4 tStraight = ((tInverseA * c) & tLinear) + Make(g_0000000141D382D0);
    const F4 tInside = b * b - Splat(4.0f) * a * c;
    const F4 tRoot = Sqrt(tInside);
    const F4 tReal = (tOnes ^ Negative(tInside)) & tCurved;
    const __m128i tMask = _mm_castps_si128((tLinear | tReal).v);
    Store(pFirst, (((b - tRoot) * tInverseA) & tReal) + tStraight);
    Store(pSecond, (((b + tRoot) * tInverseA) & tReal) + tStraight);
    Mask4_141044AA0 tResult;
    tResult.a[0] = _mm_cvtsi128_si32(tMask);
    tResult.a[1] = _mm_cvtsi128_si32(_mm_srli_si128(tMask, 4));
    tResult.a[2] = _mm_cvtsi128_si32(_mm_srli_si128(tMask, 8));
    tResult.a[3] = _mm_cvtsi128_si32(_mm_srli_si128(tMask, 12));
    return tResult;
}
