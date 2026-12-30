#include <xmmintrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern const __m128 g_0000000141577E20;   // 0x0000000141577E20
struct Handle_1406F1BC0 { int nRaw; };
struct Sub_1406F1BC0
{
    char aPad00[0x0C];
    int nCount;                             // 0x0C
};
void sub_00000001406F2F60(Sub_1406F1BC0* pSub, const Handle_1406F1BC0* pHandle);   // 0x00000001406F2F60
struct BodyId_1406F1C60
{
    int nIndex;                             // 0x00
    unsigned short nWorld;                  // 0x04
    unsigned short nRevision;               // 0x06
};
struct Node_1406F1C60
{
    char aPad00[0x30];
    int nEdge;                              // 0x30
    char aPad34[8];
    int nNext;                              // 0x3C
    char aPad40[0x60];
};
struct EdgeEnd_1406F1C60
{
    int nNext;                              // 0x00
    int n04, n08;
};
struct Edge_1406F1C60
{
    char aPad00[0x1C];
    EdgeEnd_1406F1C60 aEnds[2];                    // 0x1C
    char aPad34[0x18];
    int nAwake;                             // 0x4C
    char aPad50[8];
};
struct Body_1406F1C60
{
    int nIndex;                             // 0x000
    char aPad004[0x2C];
    __m128 v030;                            // 0x030
    __m128 v040;                            // 0x040
    char aPad050[0xE0];
    __m128 v130;                            // 0x130
    __m128 v140;                            // 0x140
    char aPad150[8];
    int nHead;                              // 0x158
    char aPad15C[0x20];
    float f17C;                             // 0x17C
    char aPad180[0x14];
    int nAwake;                             // 0x194
    unsigned short nWorld;                  // 0x198
    char aPad19A[0x12];
    unsigned char nMotion;                  // 0x1AC
    unsigned char n1AD;                     // 0x1AD
    bool bAwake;                            // 0x1AE
    bool bEnabled;                          // 0x1AF
    char aPad1B0[6];
    bool bLocked;                           // 0x1B6
};
struct World_1406F1C60
{
    char aPad000[0x488];
    _RTL_SRWLOCK tLock;                     // 0x488
    char aPad490[0x58];
    void (*pfnAwake)(BodyId_1406F1C60 tId);        // 0x4E8
    char aPad4F0[0x14];
    unsigned short nRevision;               // 0x504
    char aPad506[0x122];
    Node_1406F1C60* pNodes;                        // 0x628
    char aPad630[0x88];
    Edge_1406F1C60* pEdges;                        // 0x6B8
    char aPad6C0[0x130];
    Sub_1406F1BC0 tBodies;                  // 0x7F0
    Sub_1406F1BC0 tEdges;                   // 0x800
};

// Non-original: the Debug source compares and stores this parameter; the link found that every
// caller passes 1 and left only its home slot in use. The reference keeps that slot.
inline void KeepHomeSlot(const bool&) {}

// Wakes a body that sleeps and the edges of its nodes.
// 0x00000001406F1C60
void sub_00000001406F1C60(Body_1406F1C60* pBody, World_1406F1C60* pWorld, unsigned char bWake)
{
    KeepHomeSlot(bWake);
    if (pBody->nMotion == 2 || !pBody->bEnabled || pBody->bAwake == true || pBody->bLocked == true)
        return;
    if (pWorld->pfnAwake)
    {
        BodyId_1406F1C60 tId;
        tId.nIndex = pBody->nIndex;
        tId.nWorld = pBody->nWorld;
        tId.nRevision = pWorld->nRevision;
        pWorld->pfnAwake(tId);
    }
    const __m128 vZero = g_0000000141577E20;
    _mm_storeu_ps(reinterpret_cast<float*>(&pBody->v030), vZero);
    _mm_storeu_ps(reinterpret_cast<float*>(&pBody->v040), vZero);
    _mm_storeu_ps(reinterpret_cast<float*>(&pBody->v130), vZero);
    _mm_storeu_ps(reinterpret_cast<float*>(&pBody->v140), vZero);
    pBody->f17C = 0.0f;
    AcquireSRWLockExclusive(&pWorld->tLock);
    pBody->nAwake = pWorld->tBodies.nCount;
    sub_00000001406F2F60(&pWorld->tBodies, reinterpret_cast<const Handle_1406F1BC0*>(pBody));
    int nNode = pBody->nHead;
    while (nNode != -1)
    {
        Node_1406F1C60* pNode = &pWorld->pNodes[nNode];
        int nEdge = pNode->nEdge;
        nNode = pNode->nNext;
        while (nEdge != -1)
        {
            Handle_1406F1BC0 h;
            h.nRaw = nEdge >> 1;
            Edge_1406F1C60* pEdge = &pWorld->pEdges[h.nRaw];
            nEdge = pEdge->aEnds[nEdge & 1].nNext;
            if (pEdge->nAwake == -1)
            {
                pEdge->nAwake = pWorld->tEdges.nCount;
                sub_00000001406F2F60(&pWorld->tEdges, &h);
            }
        }
    }
    ReleaseSRWLockExclusive(&pWorld->tLock);
    pBody->bAwake = true;
}
