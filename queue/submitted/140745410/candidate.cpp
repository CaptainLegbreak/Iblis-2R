#include <xmmintrin.h>

static const __m128 g_00000001415782B0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415782B0
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Normalize(__m128 v)
{
    return _mm_mul_ps(v, SplatX(_mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(DotScalar(v, v)))));
}
inline bool IsNotZero(__m128 v) { return GetX(Dot(v, v)) > 1.17549435e-35f; }
inline bool IsNegative(__m128 v) { return _mm_movemask_ps(_mm_cmplt_ps(v, g_00000001415780A0)) == 15; }
inline bool IsNotPositive(__m128 v) { return _mm_movemask_ps(_mm_cmple_ps(v, g_00000001415782B0)) == 15; }

// A half edge of a hull.
struct HalfEdge_1407457F0
{
    signed char nTwin;                      // 0x00  the way to the other half: 1 or -1
    unsigned char nOrigin;                  // 0x01
    unsigned char nFace;                    // 0x02
    unsigned char nNext;                    // 0x03
};
struct Hull_1407457F0
{
    __m128 vCenter;                         // 0x00
    const __m128* pVertices;                // 0x10
    const __m128* pPlanes;                  // 0x18
    const unsigned char* pFaces;            // 0x20
    const HalfEdge_1407457F0* pEdges;       // 0x28

    __m128 GetPlane(int nFace) const { return pPlanes[nFace]; }
    int GetEdge(int nFace) const { return pFaces[nFace]; }
    int GetNext(int nEdge) const { return pEdges[nEdge].nNext; }
    int GetFullEdge(int nEdge) const { return nEdge & 0xFFFE; }
    __m128 GetOrigin(int nEdge) const { return pVertices[pEdges[nEdge].nOrigin]; }
};
// What of the two shapes a contact point comes from.
union Feature_140745410
{
    void* pAll;
    struct
    {
        unsigned char nIn;                  // 0x00
        unsigned char nOut;                 // 0x01
        unsigned char nTypeIn;              // 0x02
        unsigned char nTypeOut;             // 0x03
    };
};
struct ClipVertex_140745410
{
    __m128 vPosition;                       // 0x00
    Feature_140745410 tFeature;             // 0x10
};
struct ContactPoint_140746150
{
    __m128 vPosition;                       // 0x00
    void* pFeature;                         // 0x10
    float fSeparation;                      // 0x18
    char aUnk0x1C[0x14];                    // 0x1C
};
struct Manifold_140746150
{
    ContactPoint_140746150 aPoints[4];      // 0x00
    __m128 vNormal;                         // 0xC0
    char aUnk0xD0[0x26];                    // 0xD0
    short nPoints;                          // 0xF6
};
struct HullCapsule_140745410
{
    const Hull_1407457F0* pHull;            // 0x00
    __m128 vStart;                          // 0x10
    __m128 vEnd;                            // 0x20
    char aUnk0x30[0x10];                    // 0x30
    __m128 vHullRadius;                     // 0x40
    __m128 vRadius;                         // 0x50
    char aUnk0x60[0x10];                    // 0x60
    int nFace;                              // 0x70
};

// Cuts a segment at a plane and keeps what is behind it; the result is how many of its ends are left.
inline int ClipSegment(ClipVertex_140745410* pOut, const ClipVertex_140745410* pIn, const __m128& vNormal, const __m128& vOffset, unsigned short nEdge)
{
    int nCount = 0;
    __m128 vDistance0 = _mm_sub_ps(Dot(vNormal, pIn[0].vPosition), vOffset);
    const __m128 vDistance1 = _mm_sub_ps(Dot(vNormal, pIn[1].vPosition), vOffset);
    if (IsNotPositive(vDistance0))
        pOut[nCount++] = pIn[0];
    if (IsNotPositive(vDistance1))
        pOut[nCount++] = pIn[1];
    if (IsNegative(_mm_mul_ps(vDistance0, vDistance1)))
    {
        const __m128 vT = _mm_div_ps(vDistance0, _mm_sub_ps(vDistance0, vDistance1));
        pOut[nCount].vPosition = _mm_add_ps(pIn[0].vPosition, _mm_mul_ps(vT, _mm_sub_ps(pIn[1].vPosition, pIn[0].vPosition)));
        pOut[nCount].tFeature.pAll = nullptr;
        pOut[nCount].tFeature.nIn = static_cast<unsigned char>(nEdge);
        pOut[nCount].tFeature.nOut = 0;
        pOut[nCount].tFeature.nTypeIn = 1;
        pOut[nCount].tFeature.nTypeOut = 1;
        ++nCount;
    }
    return nCount;
}

// The contact of a capsule with a face of a hull: the capsule's axis is cut at the planes through the face's
// edges, and what is left gives up to two points.
// 0x0000000140745410
void sub_0000000140745410(const HullCapsule_140745410* pThis, Manifold_140746150* pManifold)
{
    const int nFace = pThis->nFace;
    ClipVertex_140745410 aClip0[2];
    aClip0[0].vPosition = pThis->vStart;
    aClip0[0].tFeature.pAll = nullptr;
    aClip0[0].tFeature.nIn = static_cast<unsigned char>(nFace);
    aClip0[0].tFeature.nOut = 0;
    aClip0[0].tFeature.nTypeIn = 0;
    aClip0[0].tFeature.nTypeOut = 2;
    aClip0[1].vPosition = pThis->vEnd;
    aClip0[1].tFeature.pAll = nullptr;
    aClip0[1].tFeature.nIn = static_cast<unsigned char>(nFace);
    aClip0[1].tFeature.nOut = 1;
    aClip0[1].tFeature.nTypeIn = 0;
    aClip0[1].tFeature.nTypeOut = 2;
    ClipVertex_140745410 aClip1[2];
    ClipVertex_140745410* pIn = aClip0;
    ClipVertex_140745410* pOut = aClip1;
    __m128 vPlane = pThis->pHull->GetPlane(nFace);
    int nEdge = pThis->pHull->GetEdge(nFace);
    const int nFirst = nEdge;
    __m128 vTail = pThis->pHull->GetOrigin(nEdge);
    int nCount = 0;
    do
    {
        const int nNext = pThis->pHull->GetNext(nEdge);
        const __m128 vHead = pThis->pHull->GetOrigin(nNext);
        __m128 vNormal = Cross(_mm_sub_ps(vHead, vTail), vPlane);
        if (IsNotZero(vNormal))
        {
            vNormal = Normalize(vNormal);
            __m128 vOffset = Dot(vNormal, vTail);
            const int nFull = pThis->pHull->GetFullEdge(nEdge);
            nCount = ClipSegment(pOut, pIn, vNormal, vOffset, nFull);
            ClipVertex_140745410* const p = pIn;
            pIn = pOut;
            pOut = p;
        }
        nEdge = nNext;
        vTail = vHead;
    } while (nEdge != nFirst && nCount == 2);
    if (nCount != 2)
        return;
    __m128 vRadius = _mm_add_ps(pThis->vHullRadius, pThis->vRadius);
    int nPoints = 0;
    for (int i = 0; i < 2; ++i)
    {
        const ClipVertex_140745410* const pVertex = &pIn[i];
        __m128 vSeparation = _mm_sub_ps(_mm_sub_ps(Dot(vPlane, pVertex->vPosition), SplatW(vPlane)), vRadius);
        if (IsNotPositive(vSeparation))
        {
            pManifold->aPoints[nPoints].vPosition = _mm_sub_ps(pVertex->vPosition, _mm_mul_ps(pThis->vRadius, vPlane));
            pManifold->aPoints[nPoints].fSeparation = GetX(vSeparation);
            pManifold->aPoints[nPoints].pFeature = pVertex->tFeature.pAll;
            ++nPoints;
        }
    }
    pManifold->vNormal = vPlane;
    pManifold->nPoints = static_cast<short>(nPoints);
}
