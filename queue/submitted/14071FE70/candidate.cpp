#include <xmmintrin.h>
#include <string.h>

typedef __declspec(align(1)) __m128 Vector4;

struct Arena_14071E320;
void* sub_000000014071E320(Arena_14071E320* pArena, int nSize);   // 0x000000014071E320

struct ManifoldPoint_1407457F0
{
    char aUnk0x00[0x30];                    // 0x00
};
struct Manifold_14071FE70
{
    char aUnk0x00[0xF6];                    // 0x00
    short nPoints;                          // 0xF6
    char aUnk0xF8[8];                       // 0xF8
};
struct Contact_14071FE70
{
    char aUnk0x00[0x30];                    // 0x00
    Manifold_14071FE70* pManifolds;         // 0x30
    int nManifolds;                         // 0x38
    char aUnk0x3C[0x1C];                    // 0x3C
};
struct World_14071FE70
{
    char aUnk0x000[0x88];                   // 0x000
    char tArena[0x630];                     // 0x088
    Contact_14071FE70* pContacts;           // 0x6B8
};
struct Step_14071FE70
{
    Vector4 a00[4];                         // 0x00
};
struct SolverInput_14071FE70
{
    Step_14071FE70 tStep;                   // 0x00
    World_14071FE70* pWorld;                // 0x40
    const int* pBodies;                     // 0x48
    int nBodies;                            // 0x50
    const int* pContacts;                   // 0x58
    int nContacts;                          // 0x60
    const int* pJoints;                     // 0x68
    int nJoints;                            // 0x70
};
struct Vec2_14071FE70 { char a[0x20]; };
struct Vec4_14071FE70 { char a[0x40]; };
struct ContactConstraint_14071FE70 { char a[0x1F0]; };
struct ManifoldConstraint_14071FE70 { char a[0xB0]; };
struct PointConstraint_14071FE70 { char a[0x60]; };
struct PointImpulse_14071FE70 { char a[0x30]; };

struct ContactInput_14071FE70
{
    World_14071FE70* pWorld;                // 0x00
    const int* pContacts;                   // 0x08
    int nContacts;                          // 0x10
};

// Solves the contacts of one island.
struct ContactSolver_14071FE70
{
    World_14071FE70* pWorld;                // 0x00
    const int* pContacts;                   // 0x08
    int nContacts;                          // 0x10
    int n14;                                // 0x14
    ContactConstraint_14071FE70* pConstraints;   // 0x18
    ManifoldConstraint_14071FE70* pManifolds;   // 0x20
    PointConstraint_14071FE70* pPoints;     // 0x28
    PointImpulse_14071FE70* pImpulses;      // 0x30
    int nManifolds;                         // 0x38
    int nPoints;                            // 0x3C
};
struct Solver_14071FE70
{
    World_14071FE70* pWorld;                // 0x00
    ContactSolver_14071FE70 tContacts;      // 0x08
    void* p48;                              // 0x48
    Step_14071FE70 tStep;                   // 0x50
    int* pBodies;                           // 0x90
    int* pContacts;                         // 0x98
    int* pJoints;                           // 0xA0
    Vec2_14071FE70* pPositions;             // 0xA8
    Vec2_14071FE70* pVelocities;            // 0xB0
    Vec4_14071FE70* pInertias;              // 0xB8
    int nBodies;                            // 0xC0
    int nJoints;                            // 0xC4
    int nContacts;                          // 0xC8
    char aUnk0xCC[0xC];                     // 0xCC
    bool bD8;                               // 0xD8
};

// Takes the space for an island's bodies, joints and contacts and counts the contact points.
// 0x000000014071FE70
void sub_000000014071FE70(Solver_14071FE70* pThis, const SolverInput_14071FE70* pInput)
{
    pThis->pWorld = pInput->pWorld;
    pThis->tStep = pInput->tStep;
    pThis->nBodies = pInput->nBodies;
    pThis->nContacts = pInput->nContacts;
    pThis->nJoints = pInput->nJoints;
    Arena_14071E320* const pArena = reinterpret_cast<Arena_14071E320*>(pThis->pWorld->tArena);
    int* pIndices = static_cast<int*>(sub_000000014071E320(pArena, (pThis->nJoints + pThis->nContacts + pThis->nBodies) * 4));
    pThis->pBodies = pIndices;
    pThis->pContacts = pThis->pBodies + pThis->nBodies;
    pThis->pJoints = pThis->pContacts + pThis->nContacts;
    memcpy(pThis->pBodies, pInput->pBodies, pThis->nBodies * sizeof(int));
    memcpy(pThis->pContacts, pInput->pContacts, pThis->nContacts * sizeof(int));
    memcpy(pThis->pJoints, pInput->pJoints, pThis->nJoints * sizeof(int));
    pThis->pPositions = static_cast<Vec2_14071FE70*>(sub_000000014071E320(pArena, pThis->nBodies * sizeof(Vec2_14071FE70)));
    pThis->pVelocities = static_cast<Vec2_14071FE70*>(sub_000000014071E320(pArena, pThis->nBodies * sizeof(Vec2_14071FE70)));
    pThis->pInertias = static_cast<Vec4_14071FE70*>(sub_000000014071E320(pArena, pThis->nBodies * sizeof(Vec4_14071FE70)));
    ContactSolver_14071FE70* const pSolver = &pThis->tContacts;
    ContactInput_14071FE70 tInput;
    tInput.pWorld = pInput->pWorld;
    tInput.pContacts = pThis->pContacts;
    tInput.nContacts = pThis->nContacts;
    pSolver->pWorld = tInput.pWorld;
    pSolver->pContacts = tInput.pContacts;
    pSolver->nContacts = tInput.nContacts;
    pSolver->nManifolds = 0;
    pSolver->nPoints = 0;
    for (int i = 0; i < pSolver->nContacts; ++i)
    {
        const Contact_14071FE70* const pContact = &pSolver->pWorld->pContacts[pSolver->pContacts[i]];
        pSolver->nManifolds += pContact->nManifolds;
        const Manifold_14071FE70* const pManifolds = pContact->pManifolds;
        for (int j = 0; j < pContact->nManifolds; ++j)
            pSolver->nPoints += pManifolds[j].nPoints;
    }
    pSolver->pConstraints = static_cast<ContactConstraint_14071FE70*>(sub_000000014071E320(pArena, pSolver->nManifolds * sizeof(ContactConstraint_14071FE70)));
    pSolver->pManifolds = static_cast<ManifoldConstraint_14071FE70*>(sub_000000014071E320(pArena, pSolver->nManifolds * sizeof(ManifoldConstraint_14071FE70)));
    pSolver->pPoints = static_cast<PointConstraint_14071FE70*>(sub_000000014071E320(pArena, pSolver->nPoints * sizeof(PointConstraint_14071FE70)));
    pSolver->pImpulses = static_cast<PointImpulse_14071FE70*>(sub_000000014071E320(pArena, pSolver->nPoints * sizeof(PointImpulse_14071FE70)));
    pThis->bD8 = true;
}
