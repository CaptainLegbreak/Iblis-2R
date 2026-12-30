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
};
void sub_00000001406F3B50(Fixture_1406F1550* pFixture, World_1406F1550* pWorld, const Transform_1406F1550* pTransform);   // 0x00000001406F3B50

struct Item;
extern Item** g_00000001418A7498;          // 0x00000001418A7498
extern const __m128 g_0000000141577E30;    // 0x0000000141577E30
extern const float g_0000000141735578;     // 0x0000000141735578
static const __m128 g_0000000141736590 = { 1.0f, 1.0f, 1.0f, 0.0f };   // 0x0000000141736590
static const __m128 g_0000000141577DE0 = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));   // 0x0000000141577DE0

inline Transform_1406F1550 MakeTransform(__m128 vRotation, __m128 vPosition)
{
    const __m128 vTwice = _mm_add_ps(vRotation, vRotation);
    const __m128 vSquares = _mm_mul_ps(vRotation, vTwice);
    __m128 a = _mm_shuffle_ps(vSquares, vSquares, _MM_SHUFFLE(3, 0, 0, 1));
    a = _mm_and_ps(a, g_0000000141577DE0);
    __m128 b = _mm_shuffle_ps(vSquares, vSquares, _MM_SHUFFLE(3, 1, 2, 2));
    b = _mm_and_ps(b, g_0000000141577DE0);
    __m128 r0 = _mm_sub_ps(g_0000000141736590, a);
    r0 = _mm_sub_ps(r0, b);
    a = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 1, 0, 0));
    b = _mm_shuffle_ps(vTwice, vTwice, _MM_SHUFFLE(3, 2, 1, 2));
    a = _mm_mul_ps(a, b);
    b = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 c = _mm_shuffle_ps(vTwice, vTwice, _MM_SHUFFLE(3, 0, 2, 1));
    b = _mm_mul_ps(b, c);
    const __m128 r1 = _mm_add_ps(a, b);
    const __m128 r2 = _mm_sub_ps(a, b);
    a = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 2, 1));
    a = _mm_shuffle_ps(a, a, _MM_SHUFFLE(1, 3, 2, 0));
    b = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(2, 2, 0, 0));
    b = _mm_shuffle_ps(b, b, _MM_SHUFFLE(2, 0, 2, 0));
    Transform_1406F1550 t;
    c = _mm_shuffle_ps(r0, a, _MM_SHUFFLE(1, 0, 3, 0));
    t.vX = _mm_shuffle_ps(c, c, _MM_SHUFFLE(1, 3, 2, 0));
    c = _mm_shuffle_ps(r0, a, _MM_SHUFFLE(3, 2, 3, 1));
    t.vY = _mm_shuffle_ps(c, c, _MM_SHUFFLE(1, 3, 0, 2));
    t.vZ = _mm_shuffle_ps(b, r0, _MM_SHUFFLE(3, 2, 1, 0));
    t.vPosition = vPosition;
    return t;
}
inline Transform_1406F1550 MakeTransform(const Pose_1406F1710& rPose) { return MakeTransform(rPose.vRotation, rPose.vPosition); }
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

inline __m128 Normalize4(__m128 v)
{
    __m128 t = _mm_mul_ps(v, v);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
    const float fLength = _mm_cvtss_f32(_mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_set1_ps(1.0f / fLength), v);
}
inline __m128 TransformPoint(const Pose_1406F1710& tPose, __m128 v) { return _mm_add_ps(Rotate(tPose.vRotation, v), tPose.vPosition); }
struct BodyHandle_1406F2030
{
    int nIndex;                             // 0x00
    unsigned short nRevision;               // 0x04
    unsigned short nWorld;                  // 0x06
};
inline World_1406F1550* GetWorld(BodyHandle_1406F2030 tBody) { return reinterpret_cast<World_1406F1550*>(g_00000001418A7498[tBody.nWorld]); }
inline bool IsFinite4(__m128 v)
{
    const __m128 vMask = g_0000000141577E30;
    return !_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, vMask), vMask));
}
inline bool IsFinite3(__m128 v)
{
    const __m128 vMask = g_0000000141577E30;
    return !(_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, vMask), vMask)) & 7);
}
inline __m128 Dot4(__m128 v)
{
    __m128 t = _mm_mul_ps(v, v);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
}
inline bool IsNotZero4(__m128 v) { return _mm_cvtss_f32(Dot4(v)) > g_0000000141735578; }
__declspec(safebuffers) __forceinline void SetTransform(Body_1406F1550* pBody, World_1406F1550* pWorld, Pose_1406F1710 tPose)
{
    tPose.vRotation = Normalize4(tPose.vRotation);
    pBody->tPose.vRotation = tPose.vRotation;
    pBody->tPose.vPosition = tPose.vPosition;
    pBody->vCenterRotation = pBody->tPose.vRotation;
    pBody->vRotation0 = pBody->tPose.vRotation;
    pBody->vCenter = TransformPoint(pBody->tPose, pBody->vLocalCenter);
    pBody->vCenter0 = pBody->vCenter;
    const Transform_1406F1550 tTransform = MakeTransform(pBody->tPose);
    for (int nFixture = pBody->nFixture; nFixture != -1; nFixture = pWorld->pFixtures[nFixture].nNext)
        sub_00000001406F3B50(&pWorld->pFixtures[nFixture], pWorld, &tTransform);
}

// One item of an array, through references to both arguments.
template<class T, class I> __forceinline T& ItemAt(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }

// Puts a body somewhere else and moves its fixtures, without telling the world's trees.
// No stack cookie in the image: the link saw that 0x1406F3B50 only reads the transform.
// 0x00000001406F2030
__declspec(safebuffers) void sub_00000001406F2030(BodyHandle_1406F2030 tBody, const Pose_1406F1710* pPose)
{
    if (0x800 <= tBody.nWorld)
        return;
    World_1406F1550* const pWorld = GetWorld(tBody);
    if (!pWorld || static_cast<unsigned int>(tBody.nIndex) == 0xFFFFFFFF || tBody.nIndex < 0 || tBody.nIndex >= pWorld->nBodies)
        return;
    if (pWorld->pBodies[tBody.nIndex].nIndex != tBody.nIndex || tBody.nRevision != ItemAt(pWorld->pBodies, tBody.nIndex).nRevision)
        return;
    Pose_1406F1710 tPose;
    tPose.vRotation = pPose->vRotation;
    if (!IsFinite4(tPose.vRotation) || !IsNotZero4(tPose.vRotation))
        return;
    tPose.vPosition = pPose->vPosition;
    if (!IsFinite3(tPose.vPosition))
        return;
    SetTransform(&ItemAt(pWorld->pBodies, tBody.nIndex), pWorld, tPose);
}
