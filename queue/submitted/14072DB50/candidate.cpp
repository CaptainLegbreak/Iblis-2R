#include <emmintrin.h>

struct Item;
extern Item** g_00000001418A7498;          // 0x00000001418A7498
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const __m128 g_00000001415786D0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415786D0

struct Fixture_1406F1550
{
    char aUnk0x00[0x30];                    // 0x00
    int nContacts;                          // 0x30
    int n34;                                // 0x34
    int nBody;                              // 0x38
    int nNext;                              // 0x3C
    char aUnk0x40[0x48];                    // 0x40
    int nIndex;                             // 0x88
    int nProxy;                             // 0x8C
    unsigned short nRevision;               // 0x90
    char aUnk0x92[0x0E];                    // 0x92
};
struct ContactEdge_14072DB50
{
    int nFixture;                           // 0x00
    int nPrevious;                          // 0x04
    int nNext;                              // 0x08
};
struct Contact_14072DB50
{
    char aUnk0x00[0x14];                    // 0x00
    ContactEdge_14072DB50 aEdges[2];        // 0x14
    char aUnk0x2C[0x26];                    // 0x2C
    bool bTouching;                         // 0x52
    char aUnk0x53[5];                       // 0x53
};
struct World_14072DB50
{
    char aUnk0x000[0x628];                  // 0x000
    Fixture_1406F1550* pFixtures;           // 0x628
    int n630;                               // 0x630
    int nFixtures;                          // 0x634
    char aUnk0x638[0x80];                   // 0x638
    Contact_14072DB50* pContacts;           // 0x6B8

    bool HasFixture(int nIndex) const { return nIndex >= 0 && nIndex < nFixtures && pFixtures[nIndex].nIndex == nIndex; }
};
struct FixtureHandle_14072DB50
{
    int nIndex;                             // 0x00
    unsigned short nRevision;               // 0x04
    unsigned short nWorld;                  // 0x06
};
struct Body_1406F1550
{
    char aUnk0x000[0x158];                  // 0x000
    int nFixture;                           // 0x158
};
struct JointBodies_14072DB50
{
    char aUnk0x00[0x90];                    // 0x00
    float fInvMass0;                        // 0x90
    float fInvMass1;                        // 0x94
    char aUnk0x98[0x30];                    // 0x98
    int nBody0;                             // 0xC8
    int nBody1;                             // 0xCC
};
struct Position_14072DB50
{
    __m128 vCenter;                         // 0x00
    __m128 vRotation;                       // 0x10
};
struct Velocity_14072DB50
{
    __m128 vLinear;                         // 0x00
    __m128 vAngular;                        // 0x10
};
struct Step_14072DB50
{
    __m128 vStep;                           // 0x00
    __m128 vInvStep;                        // 0x10
    __m128 vStepRatio;                      // 0x20
    char aUnk0x30[8];                       // 0x30
    bool bWarmStart;                        // 0x38
    Position_14072DB50* pPositions;         // 0x40
    Velocity_14072DB50* pVelocities;        // 0x48
};
struct Spring_14072DB50
{
    char aUnk0x00[8];                       // 0x00
    World_14072DB50* pWorld;                // 0x08
    __m128 vMass;                           // 0x10
    __m128 vImpulse;                        // 0x20
    __m128 vSoftness;                       // 0x30
    __m128 vBias;                           // 0x40
    FixtureHandle_14072DB50 tFixture;       // 0x50
    float fFrequency;                       // 0x58
    float fDamping;                         // 0x5C
};

inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Splat(float f) { return _mm_set1_ps(f); }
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
    return Select(_mm_cmplt_ps(_mm_set1_ps(1.17549435e-35f), Abs(v)), vInverse, g_0000000141577E20);
}
inline bool IsValid(FixtureHandle_14072DB50 tFixture)
{
    if (0x800 <= tFixture.nWorld)
        return false;
    const World_14072DB50* const pWorld = reinterpret_cast<const World_14072DB50*>(g_00000001418A7498[tFixture.nWorld]);
    if (!pWorld)
        return false;
    if (!pWorld->HasFixture(tFixture.nIndex))
        return false;
    return pWorld->pFixtures[tFixture.nIndex].nRevision == tFixture.nRevision;
}

// Makes a soft joint ready for a step: its softness and bias from its frequency and damping (a tenth of the
// frequency while the body touches the joint's fixture), its mass, and the last step's impulse.
// 0x000000014072DB50
void sub_000000014072DB50(Spring_14072DB50* pThis, void*, const Body_1406F1550* pBody, const JointBodies_14072DB50* pBodies, const Step_14072DB50* pStep)
{
    const int nBody0 = pBodies->nBody0;
    const int nBody1 = pBodies->nBody1;
    const __m128 vStep = pStep->vStep;
    __m128 vInvMass = Splat(pBodies->fInvMass0 + pBodies->fInvMass1);
    pThis->vMass = Invert(vInvMass);
    float fFrequency = pThis->fFrequency;
    if (IsValid(pThis->tFixture))
    {
        int nFixture = pBody->nFixture;
        while (nFixture != -1)
        {
            const Fixture_1406F1550& rFixture = pThis->pWorld->pFixtures[nFixture];
            nFixture = rFixture.nNext;
            int nContact = rFixture.nContacts;
            while (nContact != -1)
            {
                const int nIndex = nContact >> 1;
                const int nSide = nContact & 1;
                const Contact_14072DB50& rContact = pThis->pWorld->pContacts[nIndex];
                nContact = rContact.aEdges[nSide].nNext;
                if (!rContact.bTouching)
                    continue;
                if (rContact.aEdges[1 - nSide].nFixture == pThis->tFixture.nIndex)
                    fFrequency = 0.1f * pThis->fFrequency;
            }
        }
    }
    if (fFrequency > 0.0f)
    {
        const __m128 vCenter0 = pStep->pPositions[nBody0].vCenter;
        const __m128 vCenter1 = pStep->pPositions[nBody1].vCenter;
        const __m128 vDistance = Sub(vCenter1, vCenter0);
        const __m128 vOmega = Splat(6.28318548f * fFrequency);
        const __m128 vMass = pThis->vMass;
        const __m128 vDamping = _mm_mul_ps(_mm_mul_ps(Splat(2.0f * pThis->fDamping), vOmega), vMass);
        const __m128 vStiffness = _mm_mul_ps(_mm_mul_ps(vOmega, vOmega), vMass);
        pThis->vSoftness = _mm_mul_ps(vStep, _mm_add_ps(vDamping, _mm_mul_ps(vStep, vStiffness)));
        pThis->vSoftness = Invert(pThis->vSoftness);
        pThis->vBias = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(vStep, pThis->vSoftness), vStiffness), vDistance);
        vInvMass = _mm_add_ps(vInvMass, pThis->vSoftness);
        pThis->vMass = Invert(vInvMass);
    }
    else
    {
        pThis->vSoftness = g_00000001415786D0;
        pThis->vBias = g_00000001415786D0;
    }
    if (pStep->bWarmStart)
    {
        pThis->vImpulse = _mm_mul_ps(pThis->vImpulse, pStep->vStepRatio);
        const __m128 vImpulse = pThis->vImpulse;
        __m128& rLinear0 = pStep->pVelocities[nBody0].vLinear;
        rLinear0 = _mm_sub_ps(rLinear0, _mm_mul_ps(Splat(pBodies->fInvMass0), vImpulse));
        __m128& rLinear1 = pStep->pVelocities[nBody1].vLinear;
        rLinear1 = _mm_add_ps(rLinear1, _mm_mul_ps(Splat(pBodies->fInvMass1), vImpulse));
        return;
    }
    pThis->vImpulse = g_00000001415786D0;
}
