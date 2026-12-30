#include <emmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
struct Pose_1406F1710
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
};
struct Handle_1406F1BC0 { int nRaw; };
struct Sub_1406F1BC0
{
    char aUnk0x00[0x0C];                    // 0x00
    int nCount;                             // 0x0C
};
void sub_00000001406F2F60(Sub_1406F1BC0* pSub, const Handle_1406F1BC0* pHandle);   // 0x00000001406F2F60

struct BodyDef_1406F0630
{
    Pose_1406F1710 tPose;                   // 0x00
    char nType;                             // 0x20
    float f24;                              // 0x24
    float f28;                              // 0x28
    float f2C;                              // 0x2C
    float f30;                              // 0x30
    char aUnk0x34[4];                       // 0x34
    unsigned char n38;                      // 0x38
    bool bAwake;                            // 0x39
    bool bEnabled;                          // 0x3A
    bool b3B;                               // 0x3B
    bool b3C;                               // 0x3C
    bool bLocked;                           // 0x3D
    bool b3E;                               // 0x3E
    const char* szName;                     // 0x40
    void* pUserData;                        // 0x48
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
    __m128 v0A0;                            // 0x0A0
    Transform_1406F1550 tInertia;           // 0x0B0
    Transform_1406F1550 tInvInertia;        // 0x0F0
    __m128 vForce;                          // 0x130
    __m128 vTorque;                         // 0x140
    void* pUserData;                        // 0x150
    int nFixture;                           // 0x158
    int nFixtures;                          // 0x15C
    int n160;                               // 0x160
    float fMass;                            // 0x164
    float fInvMass;                         // 0x168
    float f16C;                             // 0x16C
    float f170;                             // 0x170
    float f174;                             // 0x174
    float f178;                             // 0x178
    float f17C;                             // 0x17C
    float f180;                             // 0x180
    float f184;                             // 0x184
    float f188;                             // 0x188
    float f18C;                             // 0x18C
    int n190;                               // 0x190
    int nAwake;                             // 0x194
    unsigned short nRevision;               // 0x198
    bool b19A;                              // 0x19A
    unsigned char nDebugBin;                // 0x19B
    char szName[16];                        // 0x19C
    char nType;                             // 0x1AC
    unsigned char n1AD;                     // 0x1AD
    bool bAwake;                            // 0x1AE
    bool bEnabled;                          // 0x1AF
    bool b1B0;                              // 0x1B0
    bool b1B1;                              // 0x1B1
    bool b1B2;                              // 0x1B2
    bool b1B3;                              // 0x1B3
    bool b1B4;                              // 0x1B4
    bool b1B5;                              // 0x1B5
    bool bLocked;                           // 0x1B6
    bool b1B7;                              // 0x1B7
};
struct World_1406F1550
{
    char aUnk0x000[0x7F0];                  // 0x000
    Sub_1406F1BC0 tAwakeBodies;             // 0x7F0
};
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };     // 0x0000000141577E20
static const Transform_1406F1550 g_00000001415C35F0 = {};   // 0x00000001415C35F0

inline __m128 Normalize4(__m128 v)
{
    __m128 t = _mm_mul_ps(v, v);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}

// Sets up a new body from its definition and wakes it if asked to.
// 0x00000001406F0630
void sub_00000001406F0630(Body_1406F1550* pBody, World_1406F1550* pWorld, const BodyDef_1406F0630* pDef)
{
    const __m128 vRotation = Normalize4(pDef->tPose.vRotation);
    pBody->tPose.vRotation = vRotation;
    pBody->tPose.vPosition = pDef->tPose.vPosition;
    pBody->nFixture = -1;
    pBody->nFixtures = 0;
    pBody->n160 = -1;
    pBody->bEnabled = pDef->bEnabled;
    pBody->pUserData = pDef->pUserData;
    if (pDef->szName)
    {
        for (int i = 0; i < 15; ++i)
        {
            pBody->szName[i] = pDef->szName[i];
            if (!pBody->szName[i])
                break;
        }
        pBody->szName[15] = 0;
    }
    else
        pBody->szName[0] = 0;
    pBody->nType = pDef->nType;
    pBody->n1AD = pDef->n38;
    pBody->bEnabled = pDef->bEnabled;
    pBody->b1B0 = false;
    pBody->b1B3 = false;
    pBody->b1B1 = false;
    pBody->b1B4 = false;
    pBody->b1B2 = pDef->b3B;
    pBody->b1B5 = pDef->b3C;
    pBody->bLocked = pDef->bLocked;
    pBody->b1B7 = pDef->b3E;
    pBody->vCenterRotation = vRotation;
    pBody->vRotation0 = pBody->vCenterRotation;
    pBody->vLocalCenter = g_0000000141577E20;
    pBody->v0A0 = g_0000000141577E20;
    pBody->vCenter = pBody->tPose.vPosition;
    pBody->vCenter0 = pBody->vCenter;
    pBody->f170 = pDef->f24;
    pBody->f174 = pDef->f28;
    pBody->f178 = pDef->f2C;
    pBody->f16C = pDef->f30;
    pBody->vForce = g_0000000141577E20;
    pBody->vTorque = g_0000000141577E20;
    pBody->vLinear = g_0000000141577E20;
    pBody->vAngular = g_0000000141577E20;
    pBody->n190 = 0;
    pBody->f17C = 0.0f;
    pBody->vLocalCenter = g_0000000141577E20;
    pBody->tInertia = g_00000001415C35F0;
    pBody->tInvInertia = g_00000001415C35F0;
    if (!pBody->nType)
    {
        pBody->fMass = 1.0f;
        pBody->fInvMass = 1.0f;
    }
    else
    {
        pBody->fMass = 0.0f;
        pBody->fInvMass = 0.0f;
    }
    pBody->f180 = 0.0f;
    pBody->f184 = 0.0f;
    pBody->f188 = 0.0f;
    pBody->f18C = 1.0f;
    ++pBody->nRevision;
    pBody->b19A = false;
    pBody->nAwake = -1;
    pBody->bAwake = false;
    if (pBody->nType != 2 && pDef->bAwake == true && !pBody->bLocked)
    {
        pBody->bAwake = true;
        if (pBody->bEnabled)
        {
            pBody->nAwake = pWorld->tAwakeBodies.nCount;
            sub_00000001406F2F60(&pWorld->tAwakeBodies, reinterpret_cast<const Handle_1406F1BC0*>(pBody));
        }
    }
    pBody->nDebugBin = 0;
}
