// 0x0000000140799CD0  flood-fills the faces of a convex hull visible from a point: marks the face, records it,
// then for each neighbouring unmarked face recurses when the point is in front of it (beyond the epsilon) and
// otherwise records the edge as part of the horizon.

#include <xmmintrin.h>

struct HullFace_140799CD0;

struct HullEdge_140799CD0
{
    char aUnknown00[0x10];
    HullFace_140799CD0* pFace;      // 0x10
    char aUnknown18[0x08];
    HullEdge_140799CD0* pNext;      // 0x20
    HullEdge_140799CD0* pTwin;      // 0x28
};

struct HullFace_140799CD0
{
    char aUnknown00[0x08];
    HullEdge_140799CD0* pEdge;      // 0x08
    char aUnknown10[0x20];
    __m128 vNormal;                 // 0x30
    __m128 vCenter;                 // 0x40
    char aUnknown50[0x14];
    int nMark;                      // 0x64
};

struct Hull_140799CD0
{
    char aUnknown00[0x50];
    HullEdge_140799CD0* apHorizon[0x80];        // 0x50
    int nHorizon;                               // 0x450
    char aUnknown454[0x858 - 0x454];
    HullFace_140799CD0* apVisible[0x80];        // 0x858
    int nVisible;                               // 0xC58
    char aUnknownC5C[0xCAC - 0xC5C];
    float fEpsilon;                             // 0xCAC

    void CollectVisible(__m128 vPoint, HullEdge_140799CD0* pFrom, HullFace_140799CD0* pFace);
};

// 0x0000000140799CD0
void Hull_140799CD0::CollectVisible(__m128 vPoint, HullEdge_140799CD0* pFrom, HullFace_140799CD0* pFace)
{
    pFace->nMark = 2;
    apVisible[nVisible++] = pFace;
    HullEdge_140799CD0* pStop;
    HullEdge_140799CD0* pEdge;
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
        HullEdge_140799CD0* pTwin = pEdge->pTwin;
        HullFace_140799CD0* pNeighbour = pTwin->pFace;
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
