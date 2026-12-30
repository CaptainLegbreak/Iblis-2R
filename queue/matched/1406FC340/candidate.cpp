#include <emmintrin.h>

typedef __declspec(align(1)) __m128 Vector4;

struct Pose_1406F1710
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
struct Body_1406F1550
{
    int nIndex;                             // 0x000
    char aUnk0x004[0xC];                    // 0x004
    Pose_1406F1710 tPose;                   // 0x010
    __m128 vLinear;                         // 0x030
    __m128 vAngular;                        // 0x040
    __m128 vCenter;                         // 0x050
    __m128 vCenterRotation;                 // 0x060
    __m128 vLocalCenter;                    // 0x070
    __m128 vCenter0;                        // 0x080
    __m128 vRotation0;                      // 0x090
    char aUnk0x0A0[0x120];                  // 0x0A0
};
struct Static_1406F39D0
{
    __m128 vRotation;                       // 0x00
    __m128 vPosition;                       // 0x10
    char aUnk0x20[0x30];                    // 0x20
};
struct Filter_1406FDF20
{
    unsigned short nCategory;               // 0x00
    unsigned short nMask;                   // 0x02
    short nGroup;                           // 0x04
    unsigned char n06;                      // 0x06
    bool bAnyMask;                          // 0x07
};
struct Fixture_1406F1550
{
    char aUnk0x00[0x20];                    // 0x00
    signed char nShapeType;                 // 0x20
    char aUnk0x21[3];                       // 0x21
    int nShape;                             // 0x24
    char aUnk0x28[0x10];                    // 0x28
    int nBody;                              // 0x38
    char aUnk0x3C[0x44];                    // 0x3C
    Filter_1406FDF20 tFilter;               // 0x80
    int nIndex;                             // 0x88
    int nProxy;                             // 0x8C
    unsigned short nGeneration;             // 0x90
    unsigned short nMaterial;               // 0x92
    unsigned short nSurface;                // 0x94
    unsigned short n96;                     // 0x96
    char n98;                               // 0x98
    char aUnk0x99[7];                       // 0x99
};
struct Shape0_1406FC340 { char a[0x20]; };
struct Shape1_1406FC340 { char a[0x30]; };
struct Shape2_1406FC340 { char a[0x50]; };
struct Shape3_1406FC340 { char a[0x50]; };
struct Shape4_1406FC340 { char a[0x30]; };
struct World_1406F1550
{
    char aUnk0x000[0x501];                  // 0x000
    bool bInStep;                           // 0x501
    bool b502;                              // 0x502
    unsigned short nWorld;                  // 0x504
    char aUnk0x506[0xF2];                   // 0x506
    Body_1406F1550* pBodies;                // 0x5F8
    char aUnk0x600[0x10];                   // 0x600
    Static_1406F39D0* pStatics;             // 0x610
    char aUnk0x618[0x10];                   // 0x618
    Fixture_1406F1550* pFixtures;           // 0x628
    char aUnk0x630[0x10];                   // 0x630
    Shape0_1406FC340* pShapes0;             // 0x640
    char aUnk0x648[0x10];                   // 0x648
    Shape1_1406FC340* pShapes1;             // 0x658
    char aUnk0x660[0x10];                   // 0x660
    Shape2_1406FC340* pShapes2;             // 0x670
    char aUnk0x678[0x10];                   // 0x678
    Shape3_1406FC340* pShapes3;             // 0x688
    char aUnk0x690[0x10];                   // 0x690
    Shape4_1406FC340* pShapes4;             // 0x6A0
};
static const __m128 g_0000000141577EA0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577EA0

inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Rotate(__m128 vRotation, __m128 v)
{
    const __m128 w = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 3, 3, 3));
    const __m128 t = _mm_add_ps(Cross(vRotation, v), _mm_mul_ps(w, v));
    const __m128 c = Cross(vRotation, t);
    return _mm_add_ps(_mm_add_ps(c, c), v);
}
inline __m128 Dot4(__m128 a, __m128 b)
{
    __m128 t = _mm_mul_ps(a, b);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
}
inline __m128 Normalize4(__m128 v)
{
    const float fLength = _mm_cvtss_f32(_mm_sqrt_ss(Dot4(v, v)));
    return _mm_mul_ps(_mm_set1_ps(1.0f / fLength), v);
}
inline __m128 Lerp(__m128 a, __m128 b, __m128 t) { return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, a), t), a); }
// Blends two rotations the short way round.
inline __m128 LerpRotation(__m128 a, __m128 b, __m128 t)
{
    const __m128 vSame = _mm_cmplt_ps(g_0000000141577EA0, Dot4(b, a));
    const __m128 vNear = _mm_or_ps(_mm_andnot_ps(vSame, Negate(b)), _mm_and_ps(vSame, b));
    return Normalize4(Lerp(a, vNear, t));
}
inline void GetPoseAt(const Body_1406F1550* pBody, Pose_1406F1710* pPose, __m128 vTime)
{
    const __m128 vRotation = LerpRotation(pBody->vRotation0, pBody->vCenterRotation, vTime);
    const __m128 vOffset = Rotate(vRotation, pBody->vLocalCenter);
    pPose->vRotation = vRotation;
    pPose->vPosition = _mm_sub_ps(Lerp(pBody->vCenter0, pBody->vCenter, vTime), vOffset);
}

// Gives where a fixture's body is, at the start of the step when one is under way.
// 0x00000001406F39D0
static __declspec(noinline) Pose_1406F1710* sub_00000001406F39D0(const Fixture_1406F1550* pFixture, Pose_1406F1710* pPose, const World_1406F1550* pWorld)
{
    Pose_1406F1710 tPose;
    if (pFixture->n98 == 1)
    {
        const Body_1406F1550* const pBody = &pWorld->pBodies[pFixture->nBody];
        if (pWorld->bInStep && !pWorld->b502)
        {
            GetPoseAt(pBody, pPose, g_0000000141577EA0);
            return pPose;
        }
        tPose.vRotation = pBody->tPose.vRotation;
        tPose.vPosition = pBody->tPose.vPosition;
    }
    else
    {
        const Static_1406F39D0* const pStatic = &pWorld->pStatics[pFixture->nBody];
        tPose.vRotation = pStatic->vRotation;
        tPose.vPosition = pStatic->vPosition;
    }
    *pPose = tPose;
    return pPose;
}
struct RayInput_1406FC340;
static const __m128 g_0000000141576D50 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141576D50
struct RayOutput_1406FC340
{
    __m128 vPoint;                          // 0x00
    __m128 vNormal;                         // 0x10
    __m128 vFraction;                       // 0x20
    int nTriangle;                          // 0x30
    unsigned short nMaterial;               // 0x34
    unsigned short nSurface;                // 0x36
    short n38;                              // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40

    RayOutput_1406FC340()
        : vPoint(g_0000000141576D50), vNormal(g_0000000141576D50), vFraction(g_0000000141576D50), nTriangle(-1), nMaterial(0), nSurface(0), n38(-1), n3C(0), n40(0)
    {
    }
};
bool sub_000000014071CD80(const Shape0_1406FC340* pShape, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput, const Pose_1406F1710* pPose);   // 0x000000014071CD80
bool sub_000000014071D270(const Shape1_1406FC340* pShape, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput, const Pose_1406F1710* pPose);   // 0x000000014071D270
bool sub_000000014071C0D0(const Shape2_1406FC340* pShape, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput, const Pose_1406F1710* pPose);   // 0x000000014071C0D0
bool sub_0000000140710D80(const Shape3_1406FC340* pShape, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput, const Pose_1406F1710* pPose, void* pArg5, void* pArg6);   // 0x0000000140710D80
bool sub_000000014071A470(const Shape4_1406FC340* pShape, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput, const Pose_1406F1710* pPose);   // 0x000000014071A470

struct RayHit_1406FC340
{
    Vector4 vPoint;                         // 0x00
    Vector4 vNormal;                        // 0x10
    float fFraction;                        // 0x20
    int nTriangle;                          // 0x24
    unsigned short nMaterial;               // 0x28
    unsigned short nSurface;                // 0x2A
    unsigned short n2C;                     // 0x2C
    int nFixture;                           // 0x30
    unsigned short nGeneration;             // 0x34
    unsigned short nWorld;                  // 0x36
};
struct Query_1406FC340
{
    World_1406F1550* pWorld;                // 0x00
    Filter_1406FDF20 tFilter;               // 0x08
    RayHit_1406FC340* pHit;                 // 0x10
    bool bHit;                              // 0x18
};

template<class T> inline T AbsT(T n) { return n < T(0) ? T(-n) : n; }
inline short Abs(short n) { return AbsT(n); }
inline bool ShouldCollide(const Filter_1406FDF20& a, const Filter_1406FDF20& b)
{
    if (!a.bAnyMask)
    {
        if (!(a.nMask & b.nCategory) || !(a.nCategory & b.nMask))
            return false;
    }
    else if (!(a.nMask & b.nCategory))
        return false;
    else
        return true;
    if (!a.nGroup && !b.nGroup)
        return true;
    unsigned short nA;
    if (a.nGroup < 0)
        nA = static_cast<unsigned short>(-a.nGroup);
    else
        nA = static_cast<unsigned short>(a.nGroup);
    if (static_cast<short>(nA) == Abs(b.nGroup))
        return a.nGroup > 0 && b.nGroup > 0;
    return a.nGroup <= 0 && b.nGroup <= 0;
}
inline bool RayCast(const Fixture_1406F1550* pFixture, const World_1406F1550* pWorld, const Pose_1406F1710* pPose, RayOutput_1406FC340* pOutput, const RayInput_1406FC340* pInput)
{
    switch (pFixture->nShapeType)
    {
    case 0:
        return sub_000000014071CD80(&pWorld->pShapes0[pFixture->nShape], pOutput, pInput, pPose);
    case 1:
        return sub_000000014071D270(&pWorld->pShapes1[pFixture->nShape], pOutput, pInput, pPose);
    case 2:
        return sub_000000014071C0D0(&pWorld->pShapes2[pFixture->nShape], pOutput, pInput, pPose);
    case 3:
        return sub_0000000140710D80(&pWorld->pShapes3[pFixture->nShape], pOutput, pInput, pPose, nullptr, nullptr);
    case 4:
    default:
        return sub_000000014071A470(&pWorld->pShapes4[pFixture->nShape], pOutput, pInput, pPose);
    }
}

// Casts a ray at one fixture and keeps the hit; the result says how the search goes on.
// 0x00000001406FC340
int sub_00000001406FC340(Query_1406FC340* pQuery, Vector4* pFraction, const RayInput_1406FC340* pInput, int nFixture)
{
    World_1406F1550* const pWorld = pQuery->pWorld;
    const Fixture_1406F1550* const pFixture = &pWorld->pFixtures[nFixture];
    if (!ShouldCollide(pQuery->tFilter, pFixture->tFilter))
        return 3;
    RayOutput_1406FC340 tOutput;
    Pose_1406F1710 tPose;
    sub_00000001406F39D0(pFixture, &tPose, pWorld);
    if (!RayCast(pFixture, pWorld, &tPose, &tOutput, pInput))
        return 3;
    pQuery->bHit = true;
    pQuery->pHit->fFraction = _mm_cvtss_f32(tOutput.vFraction);
    pQuery->pHit->nTriangle = tOutput.nTriangle;
    pQuery->pHit->vNormal = tOutput.vNormal;
    pQuery->pHit->vPoint = tOutput.vPoint;
    pQuery->pHit->nWorld = pQuery->pWorld->nWorld;
    pQuery->pHit->nFixture = pFixture->nIndex;
    pQuery->pHit->nGeneration = pFixture->nGeneration;
    pQuery->pHit->n2C = pFixture->n96;
    if (pFixture->nShapeType != 3 && pFixture->nShapeType != 4)
    {
        pQuery->pHit->nMaterial = pFixture->nMaterial;
        pQuery->pHit->nSurface = pFixture->nSurface;
    }
    else
    {
        pQuery->pHit->nMaterial = tOutput.nMaterial;
        pQuery->pHit->nSurface = tOutput.nSurface;
    }
    *pFraction = tOutput.vFraction;
    return 2;
}
