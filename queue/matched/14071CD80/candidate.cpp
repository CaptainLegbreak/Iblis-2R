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
static const __m128 g_0000000141578370 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578370
static const __m128 g_0000000141578350 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x0000000141578350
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
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const __m128 g_0000000141737850 = _mm_castsi128_ps(_mm_set1_epi32(0x057A0000));   // 0x0000000141737850
struct Sphere_14071CD80
{
    __m128 vCenter;                         // 0x00
    float fRadius;                          // 0x10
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

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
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
inline __m128 Rotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(q, v), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(q, t);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}
inline __m128 InverseRotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(v, q), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(t, q);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
// One over v, or zero where v is about zero.
inline __m128 Invert(__m128 v)
{
    const __m128 vInverse = _mm_div_ps(_mm_set1_ps(1.0f), v);
    return Select(_mm_cmpgt_ps(Abs(v), g_0000000141737850), vInverse, g_0000000141577E20);
}
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline bool IsNotZero(__m128 v) { return GetX(Dot(v, v)) > 1.17549435e-35f; }
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 Length(__m128 v) { return SplatX(_mm_sqrt_ss(DotScalar(v, v))); }
inline void SetIndices(CastResult_14071DED0* pResult)
{
    pResult->nMaterial = 0;
    pResult->nIndex = 0;
    pResult->nChild = -1;
    pResult->nBone = -1;
    pResult->nUnk0x40 = 0;
    pResult->nUnk0x3C = 0;
}

// Sweeps a shape against a sphere: a ball by solving for the distance, anything else with the general shape cast.
// 0x000000014071CD80
bool sub_000000014071CD80(const Sphere_14071CD80* pSphere, CastResult_14071DED0* pResult, const CastInput_14071DED0* pInput, const Pose_14071DED0* pPose)
{
    if (pInput->nPoints > 0)
    {
        const __m128 vRadius = _mm_max_ps(Splat(0.032808397f), pInput->vRadius);
        CastPair_14071DED0 tPair;
        tPair.tProxy0.Set(&pSphere->vCenter, 1, Splat(pSphere->fRadius));
        tPair.tPose1.vPosition = pInput->vOrigin;
        tPair.tPose0 = *pPose;
        tPair.tProxy1.Set(pInput->pPoints, pInput->nPoints, vRadius);
        tPair.tPose1.vRotation = pInput->vRotation;
        tPair.vMove = _mm_sub_ps(pInput->vTarget, pInput->vOrigin);
        tPair.vMaxFraction = pInput->vMaxFraction;
        tPair.bEncroach = pInput->bEncroach;
        tPair.bUnk0xA1 = false;
        CastHit_14071DED0 tHit;
        if (sub_00000001407188D0(&tHit, &tPair))
        {
            pResult->vPoint = tHit.vPoint;
            pResult->vNormal = tHit.vNormal;
            pResult->vFraction = tHit.vFraction;
            SetIndices(pResult);
            return true;
        }
        return false;
    }
    const __m128 vCenter = pSphere->vCenter;
    const __m128 vOut = _mm_sub_ps(InverseRotate(pPose->vRotation, _mm_sub_ps(pInput->vOrigin, pPose->vPosition)), vCenter);
    const __m128 vSphereRadius = Splat(pSphere->fRadius);
    const __m128 vRadius = _mm_add_ps(vSphereRadius, pInput->vRadius);
    const __m128 vRadiusSquare = _mm_mul_ps(vRadius, vRadius);
    if (IsLess(Dot(vOut, vOut), vRadiusSquare))
    {
        if (!pInput->bEncroach)
            return false;
        __m128 vNormal = _mm_sub_ps(pInput->vTarget, pInput->vOrigin);
        if (IsNotZero(vNormal))
            vNormal = Normalize(vNormal);
        pResult->vPoint = pInput->vOrigin;
        pResult->vNormal = vNormal;
        pResult->vFraction = g_0000000141578410;
        SetIndices(pResult);
        return true;
    }
    const __m128 vMove = InverseRotate(pPose->vRotation, _mm_sub_ps(pInput->vTarget, pInput->vOrigin));
    if (!IsNotZero(vMove))
        return false;
    const __m128 vDirection = Normalize(vMove);
    const __m128 vLength = Length(vMove);
    const __m128 vAlong = Negate(Dot(vOut, vDirection));
    const __m128 vClosest = _mm_add_ps(vOut, _mm_mul_ps(vAlong, vDirection));
    const __m128 vDistanceSquare = Dot(vClosest, vClosest);
    if (IsLess(vRadiusSquare, vDistanceSquare))
        return false;
    const __m128 vDistance = _mm_sub_ps(vAlong, _mm_sqrt_ps(_mm_sub_ps(vRadiusSquare, vDistanceSquare)));
    if (IsLess(vDistance, g_00000001415780A0) || IsLess(_mm_mul_ps(pInput->vMaxFraction, vLength), vDistance))
        return false;
    __m128 vNormal = _mm_add_ps(vOut, _mm_mul_ps(vDistance, vDirection));
    if (IsNotZero(vNormal))
        vNormal = Normalize(vNormal);
    else
        vNormal = Negate(vDirection);
    const __m128 vPoint = _mm_add_ps(pSphere->vCenter, _mm_mul_ps(vSphereRadius, vNormal));
    pResult->vPoint = _mm_add_ps(pPose->vPosition, Rotate(pPose->vRotation, vPoint));
    pResult->vNormal = Rotate(pPose->vRotation, vNormal);
    pResult->vFraction = _mm_min_ps(_mm_mul_ps(vDistance, Invert(vLength)), pInput->vMaxFraction);
    SetIndices(pResult);
    return true;
}
