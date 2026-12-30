#include <emmintrin.h>

static const __m128 g_00000001415782B0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415782B0
static const __m128 g_0000000141578290 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141578290
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
static const __m128 g_0000000141578CD0 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141578CD0
static const __m128 g_0000000141578CE0 = { 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f };   // 0x0000000141578CE0
extern const float g_0000000141735578;   // 0x0000000141735578

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Length(__m128 v) { return SplatX(_mm_sqrt_ss(DotScalar(v, v))); }
inline __m128 Normalize(__m128 v)
{
    return _mm_mul_ps(v, SplatX(_mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(DotScalar(v, v)))));
}
inline bool IsNotZero(__m128 v) { return GetX(Dot(v, v)) > g_0000000141735578; }
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }

struct Segment_1407457F0
{
    __m128 vStart;                          // 0x00
    __m128 vEnd;                            // 0x10
    float fRadius;                          // 0x20
    int nIndex;                             // 0x24
};
struct Sphere_1407183F0
{
    __m128 vCenter;                         // 0x00
    float fRadius;                          // 0x10
    int nIndex;                             // 0x14

    Sphere_1407183F0() : vCenter(g_00000001415780A0), fRadius(0.0f), nIndex(-1) {}
};

// The closest points of two spheres; the result is the gap between them.
inline __m128 Closest(__m128* pOnA, __m128* pOnB, const Sphere_1407183F0* pA, const Sphere_1407183F0* pB)
{
    const __m128 vA = pA->vCenter;
    const __m128 vB = pB->vCenter;
    __m128 vNormal = _mm_sub_ps(vB, vA);
    const __m128 vSquared = Dot(vNormal, vNormal);
    const __m128 vRadiusA = _mm_set1_ps(pA->fRadius);
    const __m128 vRadiusB = _mm_set1_ps(pB->fRadius);
    const __m128 vRadius = _mm_add_ps(vRadiusA, vRadiusB);
    if (IsNotZero(vNormal))
    {
        if (IsGreater(vSquared, _mm_mul_ps(vRadius, vRadius)))
        {
            const __m128 vLength = Length(vNormal);
            vNormal = Normalize(vNormal);
            const __m128 vGap = _mm_sub_ps(vLength, vRadius);
            *pOnA = _mm_add_ps(vA, _mm_mul_ps(vRadiusA, vNormal));
            *pOnB = _mm_sub_ps(vB, _mm_mul_ps(vRadiusB, vNormal));
            return vGap;
        }
        vNormal = Normalize(vNormal);
        const __m128 vMiddle = _mm_mul_ps(g_0000000141578290, _mm_add_ps(_mm_add_ps(vA, vB), _mm_mul_ps(_mm_sub_ps(vRadiusA, vRadiusB), vNormal)));
        *pOnA = vMiddle;
        *pOnB = vMiddle;
        return g_00000001415782B0;
    }
    *pOnA = vA;
    *pOnB = vA;
    return g_00000001415782B0;
}

inline bool IsNotAbove(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmple_ps(a, b)) == 15; }
// The closest points of a segment and a sphere; the result is the gap between them.
inline __m128 Closest(__m128* pOnA, __m128* pOnB, const Segment_1407457F0* pA, const Sphere_1407183F0* pB)
{
    const __m128 vStart = pA->vStart;
    const __m128 vEnd = pA->vEnd;
    const __m128 vCenter = pB->vCenter;
    const __m128 vA = _mm_sub_ps(vEnd, vStart);
    __m128 vT = Dot(_mm_sub_ps(vCenter, vStart), vA);
    __m128 vPoint;
    if (IsNotAbove(vT, g_00000001415782B0))
    {
        vPoint = vStart;
    }
    else
    {
        const __m128 vAA = Dot(vA, vA);
        if (IsNotAbove(vAA, vT))
        {
            vPoint = vEnd;
        }
        else
        {
            vT = _mm_div_ps(vT, vAA);
            vPoint = _mm_add_ps(_mm_mul_ps(vT, vA), vStart);
        }
    }
    Sphere_1407183F0 tA;
    tA.fRadius = pA->fRadius;
    tA.vCenter = vPoint;
    return Closest(pOnA, pOnB, &tA, pB);
}
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline float GetY(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
inline __m128 VectorSet(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}
struct ContactPoint_140746150
{
    __m128 vPosition;                       // 0x00
    void* pFeature;                         // 0x10
    float fSeparation;                      // 0x18
};
struct Manifold_140746150
{
    ContactPoint_140746150 aPoints[6];      // 0x00
    __m128 vNormal;                         // 0xC0
    char aUnk0xD0[0x26];                    // 0xD0
    short nPoints;                          // 0xF6
};

// The contact of a capsule with a sphere: one point between them, or none where there is a gap.
// 0x0000000140746150
void sub_0000000140746150(Manifold_140746150* pManifold, const Segment_1407457F0* pCapsule, const Sphere_1407183F0* pSphere)
{
    Segment_1407457F0 tSegment;
    tSegment.fRadius = 0.0f;
    tSegment.vStart = pCapsule->vStart;
    tSegment.vEnd = pCapsule->vEnd;
    Sphere_1407183F0 tPoint;
    tPoint.fRadius = 0.0f;
    tPoint.vCenter = pSphere->vCenter;
    __m128 vOnA;
    __m128 vOnB;
    const __m128 vDistance = Closest(&vOnA, &vOnB, &tSegment, &tPoint);
    const __m128 vRadiusA = _mm_set1_ps(pCapsule->fRadius);
    const __m128 vRadiusB = _mm_set1_ps(pSphere->fRadius);
    const __m128 vRadius = _mm_add_ps(vRadiusA, vRadiusB);
    if (IsGreater(vDistance, vRadius))
    {
        pManifold->nPoints = 0;
        return;
    }
    pManifold->nPoints = 1;
    pManifold->aPoints[0].pFeature = nullptr;
    if (IsGreater(g_0000000141578CE0, vDistance))
    {
        const __m128 vAxis = Normalize(_mm_sub_ps(tSegment.vEnd, tSegment.vStart));
        const float x = GetX(vAxis);
        const float y = GetY(vAxis);
        const float z = GetZ(vAxis);
        if (IsGreater(SplatZ(Abs(vAxis)), g_0000000141578CD0))
            pManifold->vNormal = VectorSet(z, 0.0f, -x, 0.0f);
        else
            pManifold->vNormal = VectorSet(y, -x, 0.0f, 0.0f);
        pManifold->vNormal = Normalize(pManifold->vNormal);
        pManifold->aPoints[0].vPosition = vOnA;
        pManifold->aPoints[0].fSeparation = GetX(Negate(vRadius));
        return;
    }
    const __m128 vNormal = _mm_div_ps(_mm_sub_ps(vOnB, vOnA), vDistance);
    const __m128 vMiddle = _mm_mul_ps(g_0000000141578CD0, _mm_add_ps(_mm_add_ps(vOnA, vOnB), _mm_mul_ps(_mm_sub_ps(vRadiusA, vRadiusB), vNormal)));
    pManifold->vNormal = vNormal;
    pManifold->aPoints[0].vPosition = vMiddle;
    pManifold->aPoints[0].fSeparation = GetX(_mm_sub_ps(vDistance, vRadius));
}
