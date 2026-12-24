#include <xmmintrin.h>

struct Matrix_1408A4D90
{
    __m128 aRows[4];
};

struct __declspec(align(16)) Vector_1408A4D90
{
    float x, y, z, w;
};

struct Shape_1408F5BC0
{
    char pad00[0x40];
    Vector_1408A4D90 tMin;     // 0x40
    Vector_1408A4D90 tMax;     // 0x50
};

struct Thing_1408F5BC0
{
    char pad00[0x20];
    unsigned int nMask;         // 0x20
};

struct World_1408F5BC0
{
    char pad00[0xC8];
    unsigned int nMask;         // 0xC8
    char padCC[0x4];
    Matrix_1408A4D90 tClip;     // 0xD0
    char pad110[0x8];
    char tResults[0x8];         // 0x118
};

// What the query hands to each candidate.
struct Candidate_1408F5BC0
{
    Shape_1408F5BC0* pShape;    // 0x00
    Thing_1408F5BC0* pThing;    // 0x08
    void* pUser;                // 0x10
    int nIndex;                 // 0x18
};

// The visitor's captures.
struct Visitor_1408F5BC0
{
    World_1408F5BC0* pWorld;    // 0x00
    void* p08;
    void* pFilter;              // 0x10
    void** ppContext;           // 0x18
    void* pOwner;               // 0x20
};

// Box test against the clip volume of the matrix (min and max corners).
bool sub_00000001408A4D90(const Matrix_1408A4D90* pMatrix, Vector_1408A4D90 vMin, Vector_1408A4D90 vMax);   // 0x00000001408A4D90

// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408697B0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408697B0

// 0x00000001408F5BC0
void sub_00000001408F5BC0(Visitor_1408F5BC0* pThis, const Candidate_1408F5BC0* pCandidate)
{
    Thing_1408F5BC0* pThing = pCandidate->pThing;
    World_1408F5BC0* pWorld = pThis->pWorld;
    void* pUser = pCandidate->pUser;
    int nIndex = pCandidate->nIndex;
    if ((pThing->nMask & pWorld->nMask) == 0)
        return;
    if (!sub_00000001408A4D90(&pWorld->tClip, pCandidate->pShape->tMin, pCandidate->pShape->tMax))
        return;
    sub_00000001408697B0(nullptr, pThis->pFilter, *pThis->ppContext, nIndex, pUser, pThing, nullptr, pThis, pThis->pOwner,
                         pThis->pWorld->tResults, 1);
}
