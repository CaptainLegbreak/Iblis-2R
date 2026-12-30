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
struct FixtureDef_1406F0910
{
    char aUnk0x00[0x4D];                    // 0x00
    bool b4D;                               // 0x4D
};
int sub_00000001406F3060(IdPool_1406F3060* pPool);   // 0x00000001406F3060
struct Object_141838300;
struct Object_141838300_5;
struct Object_141838300_1;
void sub_00000001406F32F0(Object_141838300* pFixture, Object_141838300_5* pWorld, Object_141838300_1* pDef);   // 0x00000001406F32F0
void sub_00000001406F3B50(Fixture_1406F1550* pFixture, World_1406F1550* pWorld, const Transform_1406F1550* pTransform);   // 0x00000001406F3B50

static const __m128 g_0000000141736590 = { 1.0f, 1.0f, 1.0f, 0.0f };   // 0x0000000141736590
extern const __m128 g_0000000141577DE0;   // 0x0000000141577DE0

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
inline Table_1407141E0* GetBroadPhase(World_1406F1550* pWorld) { return reinterpret_cast<Table_1407141E0*>(pWorld->tBroadPhase); }
inline int GetTree(char nType)
{
    if (nType == 0)
        return 2;
    if (nType == 1)
        return 1;
    return 0;
}

// Adds a fixture to a body and to the world's tree; the result is its index.
// No stack cookie in the image: the link saw that 0x1406F3B50 only reads the transform.
// 0x00000001406F0910
__declspec(safebuffers) int sub_00000001406F0910(Body_1406F1550* pBody, World_1406F1550* pWorld, const FixtureDef_1406F0910* pDef)
{
    const int nFixture = sub_00000001406F3060(reinterpret_cast<IdPool_1406F3060*>(&pWorld->pFixtures));
    if (nFixture == -1)
        return -1;
    Fixture_1406F1550* const pFixture = &pWorld->pFixtures[nFixture];
    pFixture->nIndex = nFixture;
    sub_00000001406F32F0(reinterpret_cast<Object_141838300*>(pFixture), reinterpret_cast<Object_141838300_5*>(pWorld), reinterpret_cast<Object_141838300_1*>(const_cast<FixtureDef_1406F0910*>(pDef)));
    pFixture->b98 = true;
    pFixture->nBody = pBody->nIndex;
    pFixture->nNext = pBody->nFixture;
    pBody->nFixture = nFixture;
    ++pBody->nFixtures;
    if (pBody->bEnabled)
    {
        const int nTree = GetTree(pBody->nType);
        const Transform_1406F1550 tTransform = MakeTransform(pBody->vRotation, pBody->vPosition);
        sub_00000001406F3B50(pFixture, pWorld, &tTransform);
        pFixture->nProxy = sub_00000001407140A0(GetBroadPhase(pWorld), pFixture, pFixture->nIndex, pFixture->fMargin, nTree);
        pWorld->b500 = true;
    }
    if (pBody->nType != 2)
        sub_00000001406F0C40(pBody, pWorld);
    if (pDef->b4D)
        pBody->b1B1 = true;
    return nFixture;
}
