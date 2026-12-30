#include <emmintrin.h>

namespace
{
struct HullFace_140729FC0;

struct HullEdge_140729FC0
{
    char aUnknown00[0x10];
    HullFace_140729FC0* pFace;      // 0x10
    char aUnknown18[0x08];
    HullEdge_140729FC0* pNext;      // 0x20
    HullEdge_140729FC0* pTwin;      // 0x28
};

struct HullFace_140729FC0
{
    char aUnknown00[0x08];
    HullEdge_140729FC0* pEdge;      // 0x08
    char aUnknown10[0x20];
    __m128 vNormal;                 // 0x30
    __m128 vCenter;                 // 0x40
    char aUnknown50[0x14];
    int nMark;                      // 0x64
};

struct Hull_140729FC0
{
    char aUnknown00[0x50];
    HullEdge_140729FC0* apHorizon[0x80];        // 0x50
    int nHorizon;                               // 0x450
    char aUnknown454[0x858 - 0x454];
    HullFace_140729FC0* apVisible[0x80];        // 0x858
    int nVisible;                               // 0xC58
    char aUnknownC5C[0xCAC - 0xC5C];
    float fEpsilon;                             // 0xCAC

    void CollectVisible(__m128 vPoint, HullEdge_140729FC0* pFrom, HullFace_140729FC0* pFace);
    void CollectVisibleFirst(__m128 vPoint, HullEdge_140729FC0* pFrom, HullFace_140729FC0* pFace);
};

// 0x0000000140729FC0
__declspec(noinline) void Hull_140729FC0::CollectVisible(__m128 vPoint, HullEdge_140729FC0* pFrom, HullFace_140729FC0* pFace)
{
    pFace->nMark = 2;
    apVisible[nVisible++] = pFace;
    HullEdge_140729FC0* pStop;
    HullEdge_140729FC0* pEdge;
    if (!pFrom)
    {
        pStop = pFace->pEdge;
        pEdge = pStop;
    }
    else
    {
        pStop = pFrom;
        pEdge = pFrom->pNext;
    }
    do
    {
        HullEdge_140729FC0* pTwin = pEdge->pTwin;
        HullFace_140729FC0* pNeighbour = pTwin->pFace;
        if (pNeighbour->nMark == 0)
        {
            __m128 v = _mm_mul_ps(_mm_sub_ps(vPoint, pNeighbour->vCenter), pNeighbour->vNormal);
            __m128 vYZ = _mm_shuffle_ps(v, v, 0x99);
            __m128 vSum = _mm_add_ss(v, vYZ);
            vSum = _mm_add_ss(vSum, _mm_shuffle_ps(vYZ, vYZ, 0x55));
            if (_mm_cvtss_f32(vSum) > fEpsilon)
                CollectVisible(vPoint, pTwin, pNeighbour);
            else
                apHorizon[nHorizon++] = pEdge;
        }
        pEdge = pEdge->pNext;
    } while (pEdge != pStop);
}

// The first step, inlined: the recursion itself is the function above.
__forceinline void Hull_140729FC0::CollectVisibleFirst(__m128 vPoint, HullEdge_140729FC0* pFrom, HullFace_140729FC0* pFace)
{
    pFace->nMark = 2;
    apVisible[nVisible++] = pFace;
    HullEdge_140729FC0* pStop;
    HullEdge_140729FC0* pEdge;
    if (!pFrom)
    {
        pStop = pFace->pEdge;
        pEdge = pStop;
    }
    else
    {
        pStop = pFrom;
        pEdge = pFrom->pNext;
    }
    do
    {
        HullEdge_140729FC0* pTwin = pEdge->pTwin;
        HullFace_140729FC0* pNeighbour = pTwin->pFace;
        if (pNeighbour->nMark == 0)
        {
            __m128 v = _mm_mul_ps(_mm_sub_ps(vPoint, pNeighbour->vCenter), pNeighbour->vNormal);
            __m128 vYZ = _mm_shuffle_ps(v, v, 0x99);
            __m128 vSum = _mm_add_ss(v, vYZ);
            vSum = _mm_add_ss(vSum, _mm_shuffle_ps(vYZ, vYZ, 0x55));
            if (_mm_cvtss_f32(vSum) > fEpsilon)
                CollectVisible(vPoint, pTwin, pNeighbour);
            else
                apHorizon[nHorizon++] = pEdge;
        }
        pEdge = pEdge->pNext;
    } while (pEdge != pStop);
}
}

struct Face_140729D00;
struct Vertex_140729D00
{
    int nHeapIndex;                         // 0x00
    Vertex_140729D00* pPrevious;            // 0x08
    Vertex_140729D00* pNext;                // 0x10
    Face_140729D00* pFace;                  // 0x18
    char aUnk0x20[0x10];                    // 0x20
    __m128 vPosition;                       // 0x30
};
struct Edge_140729D00
{
    int nVertex;                            // 0x00
    void* p08;                              // 0x08
    Face_140729D00* pFace;                  // 0x10
    Edge_140729D00* pPrevious;              // 0x18
    Edge_140729D00* pNext;                  // 0x20
    Edge_140729D00* pTwin;                  // 0x28
    void* p30;                              // 0x30
};
struct Face_140729D00
{
    int nIndex;                             // 0x00
    Edge_140729D00* pEdge;                  // 0x08
    Vertex_140729D00* pVertices;            // 0x10
    Face_140729D00* pPrevious;              // 0x18
    Face_140729D00* pNext;                  // 0x20
    char aUnk0x28[8];                       // 0x28
    __m128 vNormal;                         // 0x30
    __m128 vCenter;                         // 0x40
    __m128 vArea;                           // 0x50
    int n60;                                // 0x60
    int nState;                             // 0x64
};
struct Builder_140729D00
{
    char aUnk0x000[0x48];                   // 0x000
    Face_140729D00* pFaces;                 // 0x048
    Edge_140729D00* apHorizon[0x80];        // 0x050
    int nHorizon;                           // 0x450
    Face_140729D00* apNewFaces[0x80];       // 0x458
    Face_140729D00* apVisible[0x80];        // 0x858
    int nVisible;                           // 0xC58
    Face_140729D00* pFreeFaces;             // 0xC60
    void* pC68;                             // 0xC68
    Vertex_140729D00* pOrphans;             // 0xC70
    void* pHeap;                            // 0xC78
    char aUnk0xC80[0x2C];                   // 0xC80
    float fTolerance;                       // 0xCAC
};
void sub_000000014072A0A0(Builder_140729D00* pBuilder, Vertex_140729D00* pVertex);   // 0x000000014072A0A0
void sub_0000000140729830(Builder_140729D00* pBuilder);   // 0x0000000140729830
bool sub_0000000140729D00(Builder_140729D00* pBuilder, Face_140729D00* pFace, int nPass);   // 0x0000000140729D00

inline void ResetEdge(Edge_140729D00* pEdge)
{
    pEdge->nVertex = -1;
    pEdge->p08 = nullptr;
    pEdge->pFace = nullptr;
    pEdge->pPrevious = nullptr;
    pEdge->pNext = nullptr;
    pEdge->pTwin = nullptr;
    pEdge->p30 = nullptr;
}
inline void ResetEdges(Face_140729D00* pFace)
{
    Edge_140729D00* pEdge = pFace->pEdge;
    while (pEdge)
    {
        Edge_140729D00* const pNext = pEdge->pNext;
        if (pEdge->pTwin && pEdge->pTwin->pTwin == pEdge)
            pEdge->pTwin->pTwin = nullptr;
        ResetEdge(pEdge);
        pEdge = pNext;
        if (pEdge == pFace->pEdge)
            break;
    }
    pFace->pEdge = nullptr;
}
inline void ResetFace(Face_140729D00* pFace)
{
    ResetEdges(pFace);
    pFace->nIndex = -1;
    pFace->pEdge = nullptr;
    pFace->pVertices = nullptr;
    pFace->pPrevious = nullptr;
    pFace->pNext = nullptr;
    pFace->nState = 4;
}
inline void RemoveVertex(Builder_140729D00*, Vertex_140729D00* pVertex)
{
    Face_140729D00* const pFace = pVertex->pFace;
    if (pVertex == pFace->pVertices)
        pFace->pVertices = pVertex->pNext;
    else
    {
        pVertex->pPrevious->pNext = pVertex->pNext;
        if (pVertex->pNext)
            pVertex->pNext->pPrevious = pVertex->pPrevious;
    }
    pVertex->pFace = nullptr;
}
inline void OrphanVertices(Builder_140729D00* pBuilder, Face_140729D00* pFace)
{
    if (!pFace->pVertices)
        return;
    Vertex_140729D00* const pFirst = pFace->pVertices;
    Vertex_140729D00* pLast = pFirst;
    while (pLast->pNext)
        pLast = pLast->pNext;
    pLast->pNext = pBuilder->pOrphans;
    pBuilder->pOrphans = pFirst;
    pFace->pVertices = nullptr;
}
inline void RemoveVisibleFaces(Builder_140729D00* pBuilder)
{
    for (int i = 0; i < pBuilder->nVisible; ++i)
    {
        Face_140729D00* const pFace = pBuilder->apVisible[i];
        OrphanVertices(pBuilder, pFace);
        if (pFace->pPrevious)
            pFace->pPrevious->pNext = pFace->pNext;
        if (pFace->pNext)
            pFace->pNext->pPrevious = pFace->pPrevious;
        if (pFace == pBuilder->pFaces)
            pBuilder->pFaces = pFace->pNext;
        ResetFace(pFace);
        pBuilder->apVisible[i] = nullptr;
    }
}

// Adds a vertex to the hull: drops the faces it sees, closes the hole and joins faces that aren't convex.
// 0x000000014072A2F0
void sub_000000014072A2F0(Builder_140729D00* pBuilder, Vertex_140729D00* pVertex)
{
    pBuilder->pOrphans = nullptr;
    Face_140729D00* const pFace = pVertex->pFace;
    RemoveVertex(pBuilder, pVertex);
    pBuilder->nHorizon = 0;
    pBuilder->nVisible = 0;
    reinterpret_cast<Hull_140729FC0*>(pBuilder)->CollectVisibleFirst(pVertex->vPosition, nullptr, reinterpret_cast<HullFace_140729FC0*>(pFace));
    sub_000000014072A0A0(pBuilder, pVertex);
    RemoveVisibleFaces(pBuilder);
    for (int i = 0; i < pBuilder->nHorizon; ++i)
    {
        Face_140729D00* const pNew = pBuilder->apNewFaces[i];
        if (!pNew->nState)
        {
            bool bMerged = true;
            while (bMerged)
                bMerged = sub_0000000140729D00(pBuilder, pNew, 0);
        }
    }
    for (int i = 0; i < pBuilder->nHorizon; ++i)
    {
        Face_140729D00* const pNew = pBuilder->apNewFaces[i];
        if (pNew->nState == 3)
        {
            pNew->nState = 0;
            bool bMerged = true;
            while (bMerged)
                bMerged = sub_0000000140729D00(pBuilder, pNew, 1);
        }
    }
    sub_0000000140729830(pBuilder);
    pBuilder->nHorizon = 0;
    Face_140729D00* pFree = pBuilder->pFreeFaces;
    while (pFree)
    {
        Face_140729D00* const pNext = pFree->pNext;
        ResetFace(pFree);
        pFree = pNext;
    }
    pBuilder->pFreeFaces = nullptr;
}
