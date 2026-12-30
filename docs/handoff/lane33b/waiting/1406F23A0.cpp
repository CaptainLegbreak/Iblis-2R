#include <emmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct Fixture_1406F1550
{
    char aUnk0x00[0x30];                    // 0x00
    int nContacts;                          // 0x30
    int n34;                                // 0x34
    int nBody;                              // 0x38
    int nNext;                              // 0x3C
    char aUnk0x40[0x30];                    // 0x40
    float fMargin;                          // 0x70
    char aUnk0x74[0x14];                    // 0x74
    int nIndex;                             // 0x88
    int nProxy;                             // 0x8C
    char aUnk0x90[8];                       // 0x90
    bool b98;                               // 0x98
    char aUnk0x99[7];                       // 0x99
};
struct Body_1406F1550;
struct World_1406F1550
{
    char aUnk0x000[0x5F8];                  // 0x000
    Body_1406F1550* pBodies;                // 0x5F8
    int n600;                               // 0x600
    int nBodies;                            // 0x604
    char aUnk0x608[0x20];                   // 0x608
    Fixture_1406F1550* pFixtures;           // 0x628
};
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
    char aUnk0x0A0[0x10];                   // 0x0A0
    Transform_1406F1550 tInertia;           // 0x0B0
    Transform_1406F1550 tInvInertia;        // 0x0F0
    __m128 vForce;                          // 0x130
    __m128 vTorque;                         // 0x140
    char aUnk0x150[8];                      // 0x150
    int nFixture;                           // 0x158
    int nFixtures;                          // 0x15C
    float f160;                             // 0x160
    float fMass;                            // 0x164
    float fInvMass;                         // 0x168
    char aUnk0x16C[0x28];                   // 0x16C
    int nAwake;                             // 0x194
    unsigned short nRevision;               // 0x198
    char aUnk0x19A[0x12];                   // 0x19A
    char nType;                             // 0x1AC
    char aUnk0x1AD[1];                      // 0x1AD
    bool b1AE;                              // 0x1AE
    bool bEnabled;                          // 0x1AF
    char aUnk0x1B0[1];                      // 0x1B0
    bool b1B1;                              // 0x1B1
    char aUnk0x1B2[3];                      // 0x1B2
    bool b1B5;                              // 0x1B5
};
struct Body_1406F1C60;
struct World_1406F1C60;
void sub_00000001406F1C60(Body_1406F1C60* pBody, World_1406F1C60* pWorld, unsigned char bWake);   // 0x00000001406F1C60

struct Item;
extern Item** g_00000001418A7498;          // 0x00000001418A7498
extern const __m128 g_0000000141577E30;    // 0x0000000141577E30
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

struct BodyHandle_1406F23A0
{
    int nIndex;                             // 0x00
    unsigned short nRevision;               // 0x04
    unsigned short nWorld;                  // 0x06
};
inline World_1406F1550* GetWorld(BodyHandle_1406F23A0 tBody) { return reinterpret_cast<World_1406F1550*>(g_00000001418A7498[tBody.nWorld]); }
inline bool IsFinite4(__m128 v)
{
    const __m128 vMask = g_0000000141577E30;
    return !_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, vMask), vMask));
}
inline bool IsFinite3(__m128 v)
{
    const __m128 vMask = g_0000000141577E30;
    return !(_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, g_0000000141577E30), g_0000000141577E30)) & 7);
}
// One item of an array, through references to both arguments.
template<class T, class I> __forceinline T& ItemAt(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }

inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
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
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }
inline __m128 InverseRotate(__m128 vRotation, __m128 v)
{
    const __m128 w = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 3, 3, 3));
    const __m128 t = _mm_add_ps(Cross(v, vRotation), _mm_mul_ps(w, v));
    const __m128 c = Cross(t, vRotation);
    return _mm_add_ps(_mm_add_ps(c, c), v);
}
inline __m128 Transform3(const Transform_1406F1550& m, __m128 v)
{
    __m128 r = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.vX);
    r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.vY));
    return _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.vZ));
}
inline __m128 Limit(__m128 v, __m128 vMax) { return _mm_mul_ps(_mm_div_ps(vMax, Length(v)), v); }

inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }
__forceinline void ApplyImpulse(Body_1406F1550* pBody, World_1406F1550* pWorld, __m128 vImpulse, __m128 vPoint, bool bWake)
{
    if (!pBody->bEnabled)
        return;
    if (bWake)
        sub_00000001406F1C60(reinterpret_cast<Body_1406F1C60*>(pBody), reinterpret_cast<World_1406F1C60*>(pWorld), 1);
    if (pBody->nAwake != -1)
    {
        pBody->vLinear = _mm_add_ps(pBody->vLinear, _mm_mul_ps(_mm_set1_ps(pBody->fInvMass), vImpulse));
        const __m128 vMaxLinear = _mm_set1_ps(787.401611f);
        if (IsGreater(Dot(pBody->vLinear, pBody->vLinear), _mm_mul_ps(vMaxLinear, vMaxLinear)))
            pBody->vLinear = Limit(pBody->vLinear, vMaxLinear);
        const __m128 vTorque = Cross(_mm_sub_ps(vPoint, pBody->vCenter), vImpulse);
        Add(pBody->vAngular, Rotate(pBody->tPose.vRotation, Transform3(pBody->tInvInertia, InverseRotate(pBody->tPose.vRotation, vTorque))));
        const __m128 vSquared = Dot(pBody->vAngular, pBody->vAngular);
        const __m128 vMaxAngular = _mm_set1_ps(47.1238899f);
        if (!pBody->b1B5 && IsGreater(vSquared, _mm_mul_ps(vMaxAngular, vMaxAngular)))
            pBody->vAngular = Limit(pBody->vAngular, vMaxAngular);
    }
}

// Applies an impulse to a body at a point of the world.
// 0x00000001406F23A0
void sub_00000001406F23A0(BodyHandle_1406F23A0 tBody, const __m128* pImpulse, const __m128* pPoint)
{
    if (0x800 <= tBody.nWorld)
        return;
    World_1406F1550* const pWorld = GetWorld(tBody);
    if (!pWorld || static_cast<unsigned int>(tBody.nIndex) == 0xFFFFFFFF || tBody.nIndex < 0 || tBody.nIndex >= pWorld->nBodies)
        return;
    if (pWorld->pBodies[tBody.nIndex].nIndex != tBody.nIndex || tBody.nRevision != ItemAt(pWorld->pBodies, tBody.nIndex).nRevision)
        return;
    const __m128 vImpulse = _mm_loadu_ps(reinterpret_cast<const float*>(pImpulse));
    if (!IsFinite3(vImpulse))
        return;
    const __m128 vPoint = _mm_loadu_ps(reinterpret_cast<const float*>(pPoint));
    if (!IsFinite3(vPoint))
        return;
    ApplyImpulse(&ItemAt(pWorld->pBodies, tBody.nIndex), pWorld, vImpulse, vPoint, true);
}
