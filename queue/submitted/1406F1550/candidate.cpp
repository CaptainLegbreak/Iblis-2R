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
struct Table_1407141E0;
struct Pool_1406F4280;
struct IdPool_1406F3060;
struct Chain_1406F4280;
struct World_1406F1550
{
    char aUnk0x000[0x500];                  // 0x000
    bool b500;                              // 0x500
    char aUnk0x501[0x1F];                   // 0x501
    char tBroadPhase[0x108];                // 0x520
    Fixture_1406F1550* pFixtures;           // 0x628
    char aUnk0x630[0x1C0];                  // 0x630
    int* pAwakeBodies;                      // 0x7F0
};
struct Body_1406F1550
{
    int nIndex;                             // 0x000
    char aUnk0x004[0xC];                    // 0x004
    __m128 vPosition;                       // 0x010
    __m128 vRotation;                       // 0x020
    __m128 vLinear;                         // 0x030
    __m128 vAngular;                        // 0x040
    char aUnk0x050[0x60];                   // 0x050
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
    char aUnk0x198[0x14];                   // 0x198
    char nType;                             // 0x1AC
    char aUnk0x1AD[1];                      // 0x1AD
    bool b1AE;                              // 0x1AE
    bool bEnabled;                          // 0x1AF
    char aUnk0x1B0[1];                      // 0x1B0
    bool b1B1;                              // 0x1B1
};
void sub_00000001406F0C40(Body_1406F1550* pBody, World_1406F1550* pWorld);   // 0x00000001406F0C40
int sub_00000001407140A0(Table_1407141E0* pTable, const Fixture_1406F1550* pBounds, int nFixture, float fMargin, int nTree);   // 0x00000001407140A0
void sub_00000001406F4280(Chain_1406F4280* pChain, Pool_1406F4280* pPool);   // 0x00000001406F4280
void sub_00000001407141E0(Table_1407141E0* pTable, int nHandle);   // 0x00000001407141E0

static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const Transform_1406F1550 g_00000001415C35F0 = {};   // 0x00000001415C35F0

inline Table_1407141E0* GetBroadPhase(World_1406F1550* pWorld) { return reinterpret_cast<Table_1407141E0*>(pWorld->tBroadPhase); }
inline int GetTree(char nType)
{
    if (nType == 0)
        return 2;
    if (nType == 1)
        return 1;
    return 0;
}
inline void MoveProxy(Fixture_1406F1550* pFixture, World_1406F1550* pWorld, int nTree)
{
    if (pFixture->nProxy != -1)
    {
        sub_00000001407141E0(GetBroadPhase(pWorld), pFixture->nProxy);
        pFixture->nProxy = sub_00000001407140A0(GetBroadPhase(pWorld), pFixture, pFixture->nIndex, pFixture->fMargin, nTree);
    }
}

// Makes the body one of another kind: 0 moves, 1 is moved, 2 stands still.
// 0x00000001406F1550
void sub_00000001406F1550(Body_1406F1550* pBody, World_1406F1550* pWorld, char nType)
{
    if (nType == pBody->nType)
        return;
    pBody->nType = nType;
    if (nType == 2)
    {
        pBody->fMass = 0.0f;
        pBody->fInvMass = 0.0f;
        pBody->tInertia = g_00000001415C35F0;
        pBody->tInvInertia = g_00000001415C35F0;
        pBody->vLinear = g_0000000141577E20;
        pBody->vAngular = g_0000000141577E20;
        pBody->b1AE = false;
        if (pBody->nAwake != -1)
        {
            pWorld->pAwakeBodies[pBody->nAwake] = -1;
            pBody->nAwake = -1;
        }
    }
    else
    {
        sub_00000001406F0C40(pBody, pWorld);
    }
    pBody->vForce = g_0000000141577E20;
    pBody->vTorque = g_0000000141577E20;
    const int nTree = GetTree(pBody->nType);
    for (int nFixture = pBody->nFixture; nFixture != -1; nFixture = pWorld->pFixtures[nFixture].nNext)
    {
        sub_00000001406F4280(reinterpret_cast<Chain_1406F4280*>(&pWorld->pFixtures[nFixture]), reinterpret_cast<Pool_1406F4280*>(pWorld));
        MoveProxy(&pWorld->pFixtures[nFixture], pWorld, nTree);
    }
    pWorld->b500 = true;
}
