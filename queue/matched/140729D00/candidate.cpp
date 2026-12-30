#include <emmintrin.h>

struct Face_140729D00;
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
    void* p00;                              // 0x00
    Edge_140729D00* pEdge;                  // 0x08
    void* p10;                              // 0x10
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
    char aUnk0x050[0xC10];                  // 0x050
    Face_140729D00* pFreeFaces;             // 0xC60
    char aUnk0xC68[0x44];                   // 0xC68
    float fTolerance;                       // 0xCAC
};
void sub_0000000140729AF0(Builder_140729D00* pBuilder, Face_140729D00* pFace);   // 0x0000000140729AF0
void sub_00000001407280C0(Face_140729D00* pFace);   // 0x00000001407280C0
struct NodeList_1407299C0;
struct Target_1407299C0;
struct System_1407299C0
{
    void MoveNodes(NodeList_1407299C0* pFrom, Target_1407299C0* pTo);   // 0x00000001407299C0
};

inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }
inline float GetDistance(const Face_140729D00* pFace, __m128 vPoint) { return _mm_cvtss_f32(DotScalar(_mm_sub_ps(vPoint, pFace->vCenter), pFace->vNormal)); }
inline float GetDistance(const Builder_140729D00*, const Edge_140729D00* pEdge) { return GetDistance(pEdge->pFace, pEdge->pTwin->pFace->vCenter); }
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
inline void FreeFace(Builder_140729D00* pBuilder, Face_140729D00* pFace)
{
    if (pFace->pPrevious)
        pFace->pPrevious->pNext = pFace->pNext;
    if (pFace->pNext)
        pFace->pNext->pPrevious = pFace->pPrevious;
    if (pFace == pBuilder->pFaces)
        pBuilder->pFaces = pFace->pNext;
    pFace->pPrevious = nullptr;
    pFace->pNext = pBuilder->pFreeFaces;
    pBuilder->pFreeFaces = pFace;
    pFace->nState = 1;
}
// Joins the face behind an edge to the edge's own face.
inline void MergeFaces(Builder_140729D00* pBuilder, Edge_140729D00* pEdge)
{
    Face_140729D00* const pFace = pEdge->pFace;
    Edge_140729D00* const pTwin = pEdge->pTwin;
    Face_140729D00* const pOpposite = pTwin->pFace;
    Edge_140729D00* pEdgePrevious = pEdge->pPrevious;
    Edge_140729D00* pEdgeNext = pEdge->pNext;
    Edge_140729D00* pTwinPrevious = pTwin->pPrevious;
    Edge_140729D00* pTwinNext = pTwin->pNext;
    while (pEdgePrevious->pTwin == pTwinNext)
    {
        pEdgePrevious = pEdgePrevious->pPrevious;
        pTwinNext = pTwinNext->pNext;
    }
    while (pEdgeNext->pTwin == pTwinPrevious)
    {
        pTwinPrevious = pTwinPrevious->pPrevious;
        pEdgeNext = pEdgeNext->pNext;
    }
    Edge_140729D00* pNext = pEdgePrevious->pNext;
    while (pNext != pEdgeNext)
    {
        Edge_140729D00* const pOld = pNext;
        pNext = pOld->pNext;
        ResetEdge(pOld);
    }
    pEdgePrevious->pNext = nullptr;
    pEdgeNext->pPrevious = nullptr;
    pNext = pTwinPrevious->pNext;
    while (pNext != pTwinNext)
    {
        Edge_140729D00* const pOld = pNext;
        pNext = pOld->pNext;
        ResetEdge(pOld);
    }
    pTwinPrevious->pNext = nullptr;
    pTwinNext->pPrevious = nullptr;
    for (Edge_140729D00* p = pTwinNext; p; p = p->pNext)
        p->pFace = pFace;
    pFace->pEdge = pEdgeNext;
    pEdgeNext->pPrevious = pTwinPrevious;
    pTwinPrevious->pNext = pEdgeNext;
    pTwinNext->pPrevious = pEdgePrevious;
    pEdgePrevious->pNext = pTwinNext;
    sub_0000000140729AF0(pBuilder, pFace);
    sub_00000001407280C0(pFace);
    reinterpret_cast<System_1407299C0*>(pBuilder)->MoveNodes(reinterpret_cast<NodeList_1407299C0*>(pOpposite), reinterpret_cast<Target_1407299C0*>(pFace));
    pOpposite->pEdge = nullptr;
    FreeFace(pBuilder, pOpposite);
}

// Joins a face to a neighbour that it isn't convex with; returns whether it did.
// 0x0000000140729D00
bool sub_0000000140729D00(Builder_140729D00* pBuilder, Face_140729D00* pFace, int nPass)
{
    Edge_140729D00* pEdge = pFace->pEdge;
    bool bConcave = false;
    do
    {
        Edge_140729D00* const pTwin = pEdge->pTwin;
        const Face_140729D00* const pOpposite = pTwin->pFace;
        bool bMerge = false;
        const float fEdge = GetDistance(pBuilder, pEdge);
        const float fTwin = GetDistance(pBuilder, pTwin);
        if (nPass == 1)
        {
            if (fEdge > -pBuilder->fTolerance || fTwin > -pBuilder->fTolerance)
                bMerge = true;
        }
        else if (IsGreater(pFace->vArea, pOpposite->vArea))
        {
            if (fEdge > -pBuilder->fTolerance)
                bMerge = true;
            else if (fTwin > -pBuilder->fTolerance)
                bConcave = true;
        }
        else
        {
            if (fTwin > -pBuilder->fTolerance)
                bMerge = true;
            else if (fEdge > -pBuilder->fTolerance)
                bConcave = true;
        }
        if (bMerge)
        {
            MergeFaces(pBuilder, pEdge);
            return true;
        }
        pEdge = pEdge->pNext;
    } while (pEdge != pFace->pEdge);
    if (bConcave)
        pFace->nState = 3;
    return false;
}
