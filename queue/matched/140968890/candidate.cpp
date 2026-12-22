#include <xmmintrin.h>

struct Matrix_1409163B0
{
    __m128 aRows[4];
};

struct __declspec(align(16)) Vector_1409163B0
{
    float x, y, z, w;
};

struct Shape_140968890
{
    char pad00[0x40];
    Vector_1409163B0 tMin;     // 0x40
    Vector_1409163B0 tMax;     // 0x50
};

struct Thing_140968890
{
    char pad00[0x20];
    unsigned int nMask;         // 0x20
};

struct World_140968890
{
    char pad00[0xC8];
    unsigned int nMask;         // 0xC8
    char padCC[0x4];
    Matrix_1409163B0 tClip;     // 0xD0
    char pad110[0x8];
    char tResults[0x8];         // 0x118
};

// What the query hands to each candidate.
struct Candidate_140968890
{
    Shape_140968890* pShape;    // 0x00
    Thing_140968890* pThing;    // 0x08
    void* pUser;                // 0x10
    int nIndex;                 // 0x18
};

// The visitor's captures.
struct Visitor_140968890
{
    World_140968890* pWorld;    // 0x00
    void* p08;
    void* pFilter;              // 0x10
    void** ppContext;           // 0x18
    void* pOwner;               // 0x20
};

// Box test against the clip volume of the matrix (min and max corners).
bool sub_00000001409163B0(const Matrix_1409163B0* pMatrix, Vector_1409163B0 vMin, Vector_1409163B0 vMax);   // 0x00000001409163B0

// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408DACB0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408DACB0

// 0x0000000140968890
void sub_0000000140968890(Visitor_140968890* pThis, const Candidate_140968890* pCandidate)
{
    Thing_140968890* pThing = pCandidate->pThing;
    World_140968890* pWorld = pThis->pWorld;
    void* pUser = pCandidate->pUser;
    int nIndex = pCandidate->nIndex;
    if ((pThing->nMask & pWorld->nMask) == 0)
        return;
    if (!sub_00000001409163B0(&pWorld->tClip, pCandidate->pShape->tMin, pCandidate->pShape->tMax))
        return;
    sub_00000001408DACB0(nullptr, pThis->pFilter, *pThis->ppContext, nIndex, pUser, pThing, nullptr, pThis, pThis->pOwner,
                         pThis->pWorld->tResults, 1);
}
