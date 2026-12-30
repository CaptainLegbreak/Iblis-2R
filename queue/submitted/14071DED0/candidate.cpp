#include <emmintrin.h>

struct Proxy_14071DED0
{
    const __m128* pPoints;                  // 0x00
    int nPoints;                            // 0x08
    __m128 vRadius;                         // 0x10

    Proxy_14071DED0() {}
    void Set(const __m128* p, int n, __m128 v)
    {
        pPoints = p;
        nPoints = n;
        vRadius = v;
    }
};
struct Pose_14071DED0
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
// What the general shape cast works on.
struct CastPair_14071DED0
{
    Proxy_14071DED0 tProxy0;                // 0x00
    Proxy_14071DED0 tProxy1;                // 0x20
    Pose_14071DED0 tPose0;                  // 0x40
    Pose_14071DED0 tPose1;                  // 0x60
    __m128 vMove;                           // 0x80
    __m128 vMaxFraction;                    // 0x90
    bool bEncroach;                         // 0xA0
    bool bUnk0xA1;                          // 0xA1

    CastPair_14071DED0() : bEncroach(false), bUnk0xA1(false) {}
};
static const __m128 g_00000001415C35D0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415C35D0
static const __m128 g_00000001415C35E0 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x00000001415C35E0
static const __m128 g_0000000141578370 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578370
static const __m128 g_0000000141578350 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x0000000141578350
static const __m128 g_0000000141578420 = _mm_castsi128_ps(_mm_set1_epi32(0x3C866219));   // 0x0000000141578420
static const __m128 g_0000000141578400 = _mm_castsi128_ps(_mm_set1_epi32(0x34000000));   // 0x0000000141578400
static const __m128 g_0000000141578410 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578410
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
struct CastHit_14071DED0
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nIterations;                        // 0x30
    int nUnk0x34;                           // 0x34

    CastHit_14071DED0() : vPoint(g_0000000141578370), vNormal(g_0000000141578370), vFraction(g_0000000141578350), nIterations(0), nUnk0x34(0) {}
};
struct Triangle_14071DED0
{
    __m128 aPoints[3];                      // 0x00
    char aUnk0x30[0x50];                    // 0x30
    unsigned short nIndex;                  // 0x80
    unsigned short nMaterial;               // 0x82
};
// A shape swept from one place to another: a ball, or the points of a hull with a radius around them.
struct CastInput_14071DED0
{
    __m128 vOrigin;                         // 0x00
    __m128 vTarget;                         // 0x10
    __m128 vMaxFraction;                    // 0x20
    const __m128* pPoints;                  // 0x30
    int nPoints;                            // 0x38
    __m128 vRotation;                       // 0x40
    __m128 vRadius;                         // 0x50
    char aUnk0x60[0x12];                    // 0x60
    bool bEncroach;                         // 0x72
};
struct CastResult_14071DED0
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nChild;                             // 0x30
    unsigned short nIndex;                  // 0x34
    unsigned short nMaterial;               // 0x36
    short nBone;                            // 0x38
    int nUnk0x3C;                           // 0x3C
    int nUnk0x40;                           // 0x40
};

bool sub_00000001407188D0(CastHit_14071DED0* pHit, const CastPair_14071DED0* pPair);   // 0x00000001407188D0

inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 z = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(_mm_add_ss(v, y), z);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Min3(__m128 a, __m128 b, __m128 c) { return _mm_min_ps(_mm_min_ps(a, b), c); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline bool IsLessOrEqual(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmple_ps(a, b)) == 15; }
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 TripleProduct(__m128 a, __m128 b, __m128 c)
{
    const __m128 c0 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b0 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 c1 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 v = _mm_mul_ps(a, _mm_sub_ps(_mm_mul_ps(c1, b0), _mm_mul_ps(b1, c0)));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// Sweeps a shape against a triangle: a very small ball as a ray, anything else with the general shape cast.
// 0x000000014071DED0
bool sub_000000014071DED0(const Triangle_14071DED0* pTriangle, CastResult_14071DED0* pResult, const CastInput_14071DED0* pInput)
{
    if (IsLessOrEqual(pInput->vRadius, g_0000000141578420) && !pInput->nPoints)
    {
        __m128 vOrigin = pInput->vOrigin;
        __m128 vTarget = pInput->vTarget;
        __m128 v0 = pTriangle->aPoints[0];
        __m128 v1 = pTriangle->aPoints[1];
        __m128 v2 = pTriangle->aPoints[2];
        const __m128 vMove = _mm_sub_ps(vTarget, vOrigin);
        const __m128 vOut0 = Sub(v0, vOrigin);
        const __m128 vOut1 = Sub(v1, vOrigin);
        const __m128 vOut2 = Sub(v2, vOrigin);
        const __m128 vVolume0 = TripleProduct(vMove, vOut2, vOut1);
        const __m128 vVolume1 = TripleProduct(vMove, vOut0, vOut2);
        const __m128 vVolume2 = TripleProduct(vMove, vOut1, vOut0);
        if (IsLess(Min3(vVolume0, vVolume1, vVolume2), g_00000001415780A0))
            return false;
        const __m128 vEdge1 = _mm_sub_ps(v1, v0);
        const __m128 vEdge2 = _mm_sub_ps(v2, v0);
        const __m128 vNormal = Cross(vEdge1, vEdge2);
        const __m128 vDivisor = Negate(Dot(vMove, vNormal));
        if (IsLess(vDivisor, g_0000000141578400))
            return false;
        const __m128 vFraction = _mm_div_ps(Negate(Dot(vOut0, vNormal)), vDivisor);
        if (IsLessOrEqual(g_0000000141578410, vFraction) && IsLessOrEqual(vFraction, pInput->vMaxFraction))
        {
            pResult->vPoint = _mm_add_ps(vOrigin, _mm_mul_ps(vFraction, vMove));
            pResult->vFraction = vFraction;
            pResult->vNormal = Normalize(vNormal);
            pResult->nMaterial = pTriangle->nMaterial;
            pResult->nIndex = pTriangle->nIndex;
            pResult->nChild = -1;
            pResult->nBone = -1;
            pResult->nUnk0x40 = 0;
            pResult->nUnk0x3C = 0;
            return true;
        }
    }
    else
    {
        CastPair_14071DED0 tPair;
        tPair.tProxy0.Set(pTriangle->aPoints, 3, Splat(0.032808397f));
        tPair.tPose0.vPosition = g_00000001415C35D0;
        tPair.tPose0.vRotation = g_00000001415C35E0;
        const __m128 vRadius = _mm_max_ps(Splat(0.032808397f), pInput->vRadius);
        if (!pInput->nPoints)
        {
            tPair.tProxy1.Set(&pInput->vOrigin, 1, vRadius);
            tPair.tPose1.vPosition = g_00000001415C35D0;
            tPair.tPose1.vRotation = g_00000001415C35E0;
        }
        else
        {
            tPair.tProxy1.Set(pInput->pPoints, pInput->nPoints, vRadius);
            tPair.tPose1.vPosition = pInput->vOrigin;
            tPair.tPose1.vRotation = pInput->vRotation;
        }
        tPair.vMove = _mm_sub_ps(pInput->vTarget, pInput->vOrigin);
        tPair.vMaxFraction = pInput->vMaxFraction;
        tPair.bEncroach = pInput->bEncroach;
        CastHit_14071DED0 tHit;
        if (sub_00000001407188D0(&tHit, &tPair))
        {
            pResult->vPoint = tHit.vPoint;
            pResult->vNormal = tHit.vNormal;
            pResult->vFraction = tHit.vFraction;
            pResult->nMaterial = 0;
            pResult->nIndex = 0;
            pResult->nChild = -1;
            pResult->nBone = -1;
            pResult->nUnk0x40 = 0;
            pResult->nUnk0x3C = 0;
            return true;
        }
    }
    return false;
}
