#include <emmintrin.h>

static const __m128 g_00000001415782B0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415782B0
static const __m128 g_0000000141578240 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x0000000141578240
static const __m128 g_0000000141578290 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141578290
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
static const __m128 g_0000000141578C90 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141578C90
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
inline bool IsNegative(__m128 v) { return _mm_movemask_ps(_mm_cmplt_ps(v, g_00000001415780A0)) == 15; }
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }
inline __m128 Clamp(__m128 v, __m128 vMin, __m128 vMax) { return _mm_max_ps(vMin, _mm_min_ps(v, vMax)); }

inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline float LengthSquared(__m128 v) { return GetX(DotScalar(v, v)); }

// A half edge of a hull.
struct HalfEdge_1407457F0
{
    signed char nTwin;                      // 0x00  the way to the other half: 1 or -1
    unsigned char nOrigin;                  // 0x01
    unsigned char nFace;                    // 0x02
    unsigned char nNext;                    // 0x03
};
struct Hull_1407457F0
{
    __m128 vCenter;                         // 0x00
    const __m128* pVertices;                // 0x10
    const __m128* pPlanes;                  // 0x18
    void* p20;                              // 0x20
    const HalfEdge_1407457F0* pEdges;       // 0x28

    int GetTwin(int nEdge) const { return nEdge + pEdges[nEdge].nTwin; }
    __m128 GetOrigin(int nEdge) const { return pVertices[pEdges[nEdge].nOrigin]; }
};
struct Segment_1407457F0
{
    __m128 vStart;                          // 0x00
    __m128 vEnd;                            // 0x10
    float fRadius;                          // 0x20
    int nIndex;                             // 0x24

    Segment_1407457F0() : fRadius(0.0f), nIndex(-1) {}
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

// The closest points of two segments with a radius each; the result is the gap between them.
// 0x00000001407183F0
static __declspec(noinline) __m128 sub_00000001407183F0(__m128* pOnA, __m128* pOnB, const Segment_1407457F0* pA, const Segment_1407457F0* pB)
{
    const __m128 vStartA = pA->vStart;
    const __m128 vEndA = pA->vEnd;
    const __m128 vStartB = pB->vStart;
    const __m128 vEndB = pB->vEnd;
    const __m128 vA = _mm_sub_ps(vEndA, vStartA);
    const __m128 vB = _mm_sub_ps(vEndB, vStartB);
    const __m128 vR = _mm_sub_ps(vStartA, vStartB);
    const __m128 vAA = Dot(vA, vA);
    const __m128 vBB = Dot(vB, vB);
    const bool bLengthA = IsNotZero(vAA);
    const bool bLengthB = IsNotZero(vBB);
    Sphere_1407183F0 tA;
    Sphere_1407183F0 tB;
    tA.fRadius = pA->fRadius;
    tB.fRadius = pB->fRadius;
    if (!bLengthA && !bLengthB)
    {
        tA.vCenter = vStartA;
        tB.vCenter = vStartB;
        return Closest(pOnA, pOnB, &tA, &tB);
    }
    const __m128 vRB = Dot(vR, vB);
    __m128 vS;
    __m128 vT;
    if (!bLengthA)
    {
        vS = g_00000001415782B0;
        vT = Clamp(_mm_div_ps(vRB, vBB), g_00000001415782B0, g_0000000141578240);
    }
    else
    {
        const __m128 vRA = Dot(vR, vA);
        if (!bLengthB)
        {
            vS = Clamp(_mm_div_ps(Negate(vRA), vAA), g_00000001415782B0, g_0000000141578240);
            vT = g_00000001415782B0;
        }
        else
        {
            const __m128 vAB = Dot(vA, vB);
            const __m128 vDenominator = _mm_sub_ps(_mm_mul_ps(vAA, vBB), _mm_mul_ps(vAB, vAB));
            if (IsNotZero(vDenominator))
            {
                vS = _mm_div_ps(_mm_sub_ps(_mm_mul_ps(vAB, vRB), _mm_mul_ps(vRA, vBB)), vDenominator);
                vS = Clamp(vS, g_00000001415782B0, g_0000000141578240);
            }
            else
            {
                vS = g_00000001415782B0;
            }
            vT = _mm_div_ps(_mm_add_ps(_mm_mul_ps(vAB, vS), vRB), vBB);
            if (IsNegative(vT))
            {
                vS = Clamp(_mm_div_ps(Negate(vRA), vAA), g_00000001415782B0, g_0000000141578240);
                vT = g_00000001415782B0;
            }
            else if (IsGreater(vT, g_0000000141578240))
            {
                vS = Clamp(_mm_div_ps(_mm_sub_ps(vAB, vRA), vAA), g_00000001415782B0, g_0000000141578240);
                vT = _mm_add_ps(g_0000000141578240, _mm_setzero_ps());   // non-original: the sum only turns the register choice to the original's
            }
        }
    }
    tA.vCenter = _mm_add_ps(vStartA, _mm_mul_ps(vS, vA));
    tB.vCenter = _mm_add_ps(vStartB, _mm_mul_ps(vT, vB));
    return Closest(pOnA, pOnB, &tA, &tB);
}

struct Collision_1407457F0
{
    const Hull_1407457F0* pHull;            // 0x00
    void* p08;                              // 0x08
    __m128 vStart;                          // 0x10  the capsule's axis
    __m128 vEnd;                            // 0x20
    __m128 v30;                             // 0x30
    __m128 vRadiusA;                        // 0x40
    __m128 vRadiusB;                        // 0x50
    char aUnk0x60[0x10];                    // 0x60
    int nEdge;                              // 0x70
};
struct ContactId_1407457F0
{
    unsigned char nEdgeA;                   // 0x00
    unsigned char nEdgeB;                   // 0x01
    unsigned char nTypeA;                   // 0x02
    unsigned char nTypeB;                   // 0x03
};
struct ManifoldPoint_1407457F0
{
    __m128 vPosition;                       // 0x00
    union
    {
        ContactId_1407457F0 tId;            // 0x10
        unsigned long long nId;             // 0x10
    };
    float fSeparation;                      // 0x18
    char aUnk0x1C[0x14];                    // 0x1C
};
struct Manifold_1407457F0
{
    ManifoldPoint_1407457F0 aPoints[4];     // 0x00
    __m128 vNormal;                         // 0xC0
    char aUnk0xD0[0x26];                    // 0xD0
    short nPoints;                          // 0xF6
};


// The contact of a hull's edge with a capsule's axis.
// 0x00000001407457F0
void sub_00000001407457F0(const Collision_1407457F0* pCollision, Manifold_1407457F0* pManifold)
{
    const int nEdge = pCollision->nEdge;
    const Hull_1407457F0* const pHull = pCollision->pHull;
    const int nTwin = pHull->GetTwin(nEdge);
    Segment_1407457F0 tEdge;
    Segment_1407457F0 tAxis;
    tEdge.fRadius = 0.0f;
    tEdge.vStart = pHull->GetOrigin(nEdge);
    tEdge.vEnd = pHull->GetOrigin(nTwin);
    tAxis.fRadius = 0.0f;
    tAxis.vStart = pCollision->vStart;
    tAxis.vEnd = pCollision->vEnd;
    __m128 vOnEdge;
    __m128 vOnAxis;
    sub_00000001407183F0(&vOnEdge, &vOnAxis, &tEdge, &tAxis);
    __m128 vNormal = Cross(_mm_sub_ps(tEdge.vEnd, tEdge.vStart), _mm_sub_ps(tAxis.vEnd, tAxis.vStart));
    if (LengthSquared(vNormal) < 1.1920929e-07f)
        return;
    vNormal = Normalize(vNormal);
    const __m128 vOut = IsNegative(Dot(_mm_sub_ps(tEdge.vStart, pHull->vCenter), vNormal)) ? Negate(vNormal) : vNormal;
    const __m128 vRadius = _mm_add_ps(pCollision->vRadiusA, pCollision->vRadiusB);
    const __m128 vSeparation = _mm_sub_ps(Dot(_mm_sub_ps(vOnAxis, vOnEdge), vOut), vRadius);
    pManifold->nPoints = 1;
    pManifold->vNormal = vOut;
    pManifold->aPoints[0].vPosition = _mm_mul_ps(g_0000000141578C90, _mm_add_ps(vOnEdge, vOnAxis));
    pManifold->aPoints[0].fSeparation = GetX(vSeparation);
    pManifold->aPoints[0].nId = 0;
    pManifold->aPoints[0].tId.nEdgeA = static_cast<unsigned char>(nEdge);
    pManifold->aPoints[0].tId.nEdgeB = 0;
    pManifold->aPoints[0].tId.nTypeA = 1;
    pManifold->aPoints[0].tId.nTypeB = 1;
}
