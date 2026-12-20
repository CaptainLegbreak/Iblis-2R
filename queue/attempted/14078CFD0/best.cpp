// Closest points between two capsules (segment plus radius): writes the nearest surface point on each and returns the gap.
#include <xmmintrin.h>

extern const __m128 g_000000014165A140;   // 0x000000014165A140
extern const __m128 g_000000014165A150;   // 0x000000014165A150
extern const __m128 g_000000014165A180;   // 0x000000014165A180
extern const __m128 g_0000000141659E40;   // 0x0000000141659E40
extern const __m128 g_0000000141825860;   // 0x0000000141825860

struct Capsule_14078CFD0
{
    __m128 vStart;      // 0x00
    __m128 vEnd;        // 0x10
    float fRadius;      // 0x20
};

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 m = _mm_mul_ps(a, b);
    const __m128 yz = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, yz);
    m = _mm_add_ss(m, _mm_shuffle_ps(yz, yz, 0x55));
    return _mm_shuffle_ps(m, m, 0);
}

static inline bool IsNonZero(__m128 v)
{
    return _mm_cvtss_f32(Dot3(v, v)) > 1.1754944e-35f;
}

static inline bool AllLess(__m128 a, __m128 b)
{
    return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 0xF;
}

static inline __m128 Clamp01(__m128 v)
{
    return _mm_max_ps(g_000000014165A140, _mm_min_ps(v, g_000000014165A150));
}

static inline __m128 CopyLanes(__m128 v)
{
    __m128 r = v;
    r.m128_f32[0] = v.m128_f32[0];
    r.m128_f32[1] = v.m128_f32[1];
    r.m128_f32[2] = v.m128_f32[2];
    r.m128_f32[3] = v.m128_f32[3];
    return r;
}

static inline __m128 SphereClosest(__m128* pOutA, __m128* pOutB, __m128 vCenterA, float fRadiusA, __m128 vCenterB, float fRadiusB)
{
    const __m128 vRadiusA = _mm_set1_ps(fRadiusA);
    const __m128 vRadiusB = _mm_set1_ps(fRadiusB);
    const __m128 vRadiusSum = _mm_add_ps(vRadiusB, vRadiusA);
    const __m128 vDelta = _mm_sub_ps(vCenterB, vCenterA);
    const __m128 vDistSq = Dot3(vDelta, vDelta);
    if (_mm_cvtss_f32(vDistSq) > 1.1754944e-35f)
    {
        const float fDist = _mm_cvtss_f32(_mm_sqrt_ss(vDistSq));
        const __m128 vInvDist = _mm_set1_ps(1.0f / fDist);
        if (AllLess(_mm_mul_ps(vRadiusSum, vRadiusSum), vDistSq))
        {
            const __m128 vNormal = _mm_mul_ps(vDelta, vInvDist);
            *pOutA = _mm_add_ps(_mm_mul_ps(vRadiusA, vNormal), vCenterA);
            *pOutB = _mm_sub_ps(vCenterB, _mm_mul_ps(vRadiusB, vNormal));
            return _mm_sub_ps(_mm_set1_ps(fDist), vRadiusSum);
        }
        const __m128 vMid = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(vInvDist, vDelta), _mm_sub_ps(vRadiusA, vRadiusB)), _mm_add_ps(vCenterB, vCenterA)), g_000000014165A180);
        *pOutA = vMid;
        *pOutB = vMid;
        return g_000000014165A140;
    }
    *pOutA = vCenterA;
    *pOutB = vCenterA;
    return g_000000014165A140;
}

// 0x000000014078CFD0
__m128 sub_000000014078CFD0(__m128* pOutA, __m128* pOutB, const Capsule_14078CFD0* pA, const Capsule_14078CFD0* pB)
{
    const __m128 vStartA = pA->vStart;
    const __m128 vStartB = pB->vStart;
    const __m128 vToA = _mm_sub_ps(vStartA, vStartB);
    const __m128 vDirA = _mm_sub_ps(pA->vEnd, vStartA);
    const __m128 vDirB = _mm_sub_ps(pB->vEnd, vStartB);
    const __m128 a = Dot3(vDirA, vDirA);
    const __m128 e = Dot3(vDirB, vDirB);
    const bool bLongA = IsNonZero(a);
    const bool bLongB = IsNonZero(e);

    if (!bLongA && !bLongB)
    {
        return SphereClosest(pOutA, pOutB, vStartA, pA->fRadius, vStartB, pB->fRadius);
    }

    __m128 s;
    __m128 t;
    const __m128 f = Dot3(vToA, vDirB);
    if (!bLongA)
    {
        s = g_000000014165A140;
        t = Clamp01(_mm_div_ps(f, e));
    }
    else
    {
        const __m128 c = Dot3(vToA, vDirA);
        if (!bLongB)
        {
            t = g_000000014165A140;
            s = Clamp01(_mm_div_ps(_mm_xor_ps(g_0000000141825860, c), a));
        }
        else
        {
            const __m128 b = Dot3(vDirB, vDirA);
            const __m128 vDenom = _mm_sub_ps(_mm_mul_ps(e, a), _mm_mul_ps(b, b));
            s = g_000000014165A140;
            if (IsNonZero(vDenom))
                s = Clamp01(_mm_div_ps(_mm_sub_ps(_mm_mul_ps(b, f), _mm_mul_ps(c, e)), vDenom));
            t = _mm_div_ps(_mm_add_ps(_mm_mul_ps(b, s), f), e);
            if (AllLess(t, g_0000000141659E40))
            {
                t = g_000000014165A140;
                s = Clamp01(_mm_div_ps(_mm_xor_ps(g_0000000141825860, c), a));
            }
            else if (AllLess(g_000000014165A150, t))
            {
                t = g_000000014165A150;
                s = Clamp01(_mm_div_ps(_mm_sub_ps(b, c), a));
            }
        }
    }

    const __m128 vClosestA = CopyLanes(_mm_add_ps(_mm_mul_ps(s, vDirA), vStartA));
    const __m128 vClosestB = CopyLanes(_mm_add_ps(_mm_mul_ps(t, vDirB), vStartB));
    return SphereClosest(pOutA, pOutB, vClosestA, pA->fRadius, vClosestB, pB->fRadius);
}
