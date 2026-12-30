#include <emmintrin.h>

struct Bounds_140710B90
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
extern const __m128 g_0000000141577E40;   // 0x0000000141577E40
extern const __m128 g_0000000141577EA0;   // 0x0000000141577EA0
extern const __m128 g_00000001415781D0;   // 0x00000001415781D0
extern const __m128 g_00000001415781E0;   // 0x00000001415781E0
extern const __m128 g_00000001415781F0;   // 0x00000001415781F0

__forceinline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
__forceinline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    const __m128i vMask = _mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1);
    return _mm_and_ps(_mm_castsi128_ps(vMask), v);
}
__forceinline __m128 Max3(__m128 a, __m128 b, __m128 c) { return _mm_max_ps(_mm_max_ps(a, b), c); }
__forceinline __m128 Min3(__m128 a, __m128 b, __m128 c) { return _mm_min_ps(_mm_min_ps(a, b), c); }
__forceinline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
__forceinline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
__forceinline __m128 Dot(__m128 a, __m128 b)
{
    const __m128 v = DotScalar(a, b);
    return _mm_shuffle_ps(v, v, 0);
}
__forceinline __m128 Normalize(__m128 v)
{
    const __m128 vLength = _mm_sqrt_ss(DotScalar(v, v));
    const __m128 vInverse = _mm_div_ss(_mm_set_ss(1.0f), vLength);
    return _mm_mul_ps(_mm_shuffle_ps(vInverse, vInverse, 0), v);
}
// How far a box reaches along the three crosses of an edge with its axes.
__forceinline __m128 CrossAbs(__m128 a, __m128 b)
{
    __m128 v1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 v2 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 v3 = _mm_mul_ps(v1, v2);
    v1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 1, 0, 2));
    v2 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    return _mm_add_ps(v3, _mm_mul_ps(v1, v2));
}
__forceinline bool AnyGreater(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmplt_ps(b, a)) & 7) != 0; }
__forceinline bool IsPositive(__m128 v) { return _mm_movemask_ps(_mm_cmplt_ps(g_0000000141577EA0, v)) == 15; }
__forceinline bool Separates(__m128 vEdge, __m128 vSum, __m128 vOther, __m128 vExtent)
{
    const __m128 vAxis = Normalize(vEdge);
    const __m128 vMiddle = _mm_mul_ps(g_00000001415781D0, Abs(Cross(vAxis, vSum)));
    const __m128 vHalf = _mm_mul_ps(g_00000001415781D0, Abs(Cross(vAxis, vOther)));
    const __m128 vBox = CrossAbs(vExtent, Abs(vAxis));
    return AnyGreater(_mm_sub_ps(_mm_sub_ps(vMiddle, vHalf), vBox), g_00000001415781F0);
}

// Whether a triangle touches a box: looks for an axis that separates the two.
// 0x00000001407117B0
bool sub_00000001407117B0(const Bounds_140710B90* pBounds, __m128 vA, __m128 vB, __m128 vC)
{
    const __m128 vCenter = _mm_mul_ps(g_0000000141577E40, _mm_add_ps(pBounds->vMin, pBounds->vMax));
    const __m128 vExtent = _mm_mul_ps(g_0000000141577E40, _mm_sub_ps(pBounds->vMax, pBounds->vMin));
    const __m128 a = _mm_sub_ps(vA, vCenter);
    const __m128 b = _mm_sub_ps(vB, vCenter);
    const __m128 c = _mm_sub_ps(vC, vCenter);
    const __m128 vLow = Min3(a, b, c);
    const __m128 vHigh = Max3(a, b, c);
    const __m128 vGap = _mm_max_ps(_mm_sub_ps(vLow, vExtent), _mm_sub_ps(Negate(vExtent), vHigh));
    if (AnyGreater(vGap, g_00000001415781E0))
        return false;
    const __m128 e1 = _mm_sub_ps(vB, vA);
    const __m128 e2 = _mm_sub_ps(vC, vB);
    const __m128 e3 = _mm_sub_ps(vA, vC);
    const __m128 vNormal = Cross(e1, e2);
    const __m128 vReach = Dot(Abs(vNormal), vExtent);
    const __m128 vDistance = Abs(Dot(vNormal, a));
    if (IsPositive(_mm_sub_ps(vDistance, vReach)))
        return false;
    if (Separates(e1, _mm_add_ps(a, c), e3, vExtent))
        return false;
    if (Separates(e2, _mm_add_ps(b, a), e1, vExtent))
        return false;
    if (Separates(e3, _mm_add_ps(c, b), e2, vExtent))
        return false;
    return true;
}
