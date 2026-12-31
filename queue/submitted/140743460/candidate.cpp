#include <emmintrin.h>
#include <math.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
// A half edge of a hull.
struct HalfEdge_1407457F0
{
    signed char nTwin;                      // 0x00  the way to the other half: 1 or -1
    unsigned char nOrigin;                  // 0x01
    unsigned char nFace;                    // 0x02
    unsigned char nNext;                    // 0x03
};
static const __m128 g_00000001415781E0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415781E0
static const __m128 g_0000000141577EA0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577EA0
static const __m128 g_0000000141578C30 = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f };   // 0x0000000141578C30
static const __m128 g_0000000141578C50 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578C50

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(v, _mm_shuffle_ps(t, t, 0));
}
inline __m128 Abs(__m128 v)
{
    const __m128i n = _mm_set1_epi32(-1);
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(n, 1)), v);
}
inline __m128 Max(__m128 a, __m128 b, __m128 c) { return _mm_max_ps(_mm_max_ps(a, b), c); }
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline bool IsLessOrEqual(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmple_ps(a, b)) == 15; }
inline bool IsLong(__m128 v) { return GetX(DotScalar(v, v)) > 1.17549435e-35f; }   // 0x0000000141735578
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(z, t.vZ));
}
inline __m128 TransformPoint(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_add_ps(_mm_mul_ps(x, t.vX), t.vPosition);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(z, t.vZ));
}

struct Hull_140743460
{
    __m128 vCenter;                         // 0x00
    const __m128* pVertices;                // 0x10
    const __m128* pPlanes;                  // 0x18
    const unsigned char* pFaces;            // 0x20
    const HalfEdge_1407457F0* pEdges;       // 0x28
    int nVertices;                          // 0x30
    int nFaces;                             // 0x34
    int nEdges;                             // 0x38

    int GetEdgeCount() const { return nEdges; }
    const HalfEdge_1407457F0* GetEdge(int nEdge) const { return &pEdges[nEdge]; }
    __m128 GetPlane(int nFace) const { return pPlanes[nFace]; }
    __m128 GetOrigin(int nEdge) const { return pVertices[pEdges[nEdge].nOrigin]; }
    __m128 GetCenter() const { return vCenter; }
    __m128 GetEdgeVector(int nEdge) const
    {
        const HalfEdge_1407457F0* pEdge = &pEdges[nEdge];
        const HalfEdge_1407457F0* pTwin = pEdge + pEdge->nTwin;
        return _mm_sub_ps(pVertices[pTwin->nOrigin], pVertices[pEdge->nOrigin]);
    }
};
enum { SEPARATION_NONE = 0, SEPARATION_EDGES = 3 };
// The way apart that was found, and what it goes by.
struct Separation_140743460
{
    __m128 vSeparation;                     // 0x00
    int nIndex0;                            // 0x10
    int nIndex1;                            // 0x14
    int nKind;                              // 0x18

    void Clear()
    {
        vSeparation = Negate(g_0000000141578C30);
        nIndex0 = -1;
        nIndex1 = -1;
        nKind = SEPARATION_NONE;
    }
};
struct HullPair_140743460
{
    Transform_1406F1550 t1To0;              // 0x00
    char aUnk0x40[0x40];                    // 0x40
    const Hull_140743460* pHull0;           // 0x80
    const Hull_140743460* pHull1;           // 0x88
    __m128 vRadius;                         // 0x90
    char aUnk0xA0[0x20];                    // 0xA0
    Separation_140743460 tEdges;            // 0xC0
};
// What kept two hulls apart the last time.
struct SeparationCache_140743460
{
    float fSeparation;                      // 0x00
    unsigned char nIndex0;                  // 0x04
    unsigned char nIndex1;                  // 0x05
    unsigned char nKind;                    // 0x06
};
struct Edge_140743460
{
    __m128 vNormal0;                        // 0x00
    __m128 vNormal1;                        // 0x10
    __m128 vWay;                            // 0x20
};

// Looks for a direction across an edge of each of two hulls that keeps them apart. Only pairs of edges whose arcs
// cross make a face of the difference of the two hulls. Returns false, and what keeps them apart, where one is found.
// 0x0000000140743460
bool sub_0000000140743460(HullPair_140743460* pThis, SeparationCache_140743460* pCache)
{
    pThis->tEdges.Clear();
    Edge_140743460 aEdges[128];
    const int nEdges0 = pThis->pHull0->GetEdgeCount();
    for (int i = 0; i < nEdges0; i += 2)
    {
        const HalfEdge_1407457F0* const pEdge = pThis->pHull0->GetEdge(i);
        const HalfEdge_1407457F0* const pTwin = pEdge + 1;
        Edge_140743460* const p = &aEdges[i >> 1];
        p->vNormal0 = pThis->pHull0->GetPlane(pEdge->nFace);
        p->vNormal1 = pThis->pHull0->GetPlane(pTwin->nFace);
        p->vWay = pThis->pHull0->GetEdgeVector(i);
    }
    const int nEdges1 = pThis->pHull1->GetEdgeCount();
    for (int j = 0; j < nEdges1; j += 2)
    {
        const HalfEdge_1407457F0* const pEdge = pThis->pHull1->GetEdge(j);
        const HalfEdge_1407457F0* const pTwin = pEdge + 1;
        __m128 vNormal0 = pThis->pHull1->GetPlane(pEdge->nFace);
        __m128 vNormal1 = pThis->pHull1->GetPlane(pTwin->nFace);
        __m128 vWay = pThis->pHull1->GetEdgeVector(j);
        vNormal0 = Rotate(pThis->t1To0, vNormal0);
        vNormal1 = Rotate(pThis->t1To0, vNormal1);
        vWay = Rotate(pThis->t1To0, vWay);
        for (int k = 0; k < nEdges0 >> 1; ++k)
        {
            const int i = k << 1;
            const Edge_140743460* const p = &aEdges[k];
            const __m128 v1 = p->vNormal1;
            const __m128 vWay0 = p->vWay;
            const __m128 v0 = p->vNormal0;
            const __m128 vCBA = Dot(vNormal0, vWay0);
            const __m128 vDBA = Dot(vNormal1, vWay0);
            const __m128 vADC = Dot(v0, vWay);
            const __m128 vBDC = Dot(v1, vWay);
            if (IsLessOrEqual(g_00000001415781E0, Max(Mul(vCBA, vDBA), Mul(vADC, vBDC), Mul(vCBA, vBDC))))
                continue;
            __m128 vNormal = Cross(vWay0, vWay);
            if (!IsLong(vNormal))
                continue;
            vNormal = Normalize(vNormal);
            const __m128 vPoint0 = pThis->pHull0->GetOrigin(i);
            const __m128 vPoint1 = pThis->pHull1->GetOrigin(j);
            const __m128 vOut1 = Rotate(pThis->t1To0, Sub(vPoint1, pThis->pHull1->GetCenter()));
            const __m128 vOut0 = Sub(vPoint0, pThis->pHull0->GetCenter());
            const __m128 vFar0 = Dot(vNormal, vOut0);
            const __m128 vFar1 = Dot(vNormal, vOut1);
            const __m128 vBy0 = _mm_cmpgt_ps(Abs(vFar0), Abs(vFar1));
            const __m128 vBack0 = _mm_cmplt_ps(vFar0, g_0000000141578C50);
            const __m128 vBack1 = _mm_cmplt_ps(g_0000000141578C50, vFar1);
            const __m128 vBack = _mm_or_ps(_mm_andnot_ps(vBy0, vBack1), _mm_and_ps(vBack0, vBy0));
            vNormal = Select(vBack, Negate(vNormal), vNormal);
            const __m128 vSeparation = Sub(Dot(vNormal, Sub(TransformPoint(pThis->t1To0, vPoint1), vPoint0)), pThis->vRadius);
            if (IsLess(g_0000000141577EA0, vSeparation))
            {
                pCache->nKind = SEPARATION_EDGES;
                pCache->fSeparation = GetX(vSeparation);
                pCache->nIndex0 = (unsigned char)i;
                pCache->nIndex1 = (unsigned char)j;
                return false;
            }
            if (IsLess(pThis->tEdges.vSeparation, vSeparation))
            {
                pThis->tEdges.nKind = SEPARATION_EDGES;
                pThis->tEdges.vSeparation = vSeparation;
                pThis->tEdges.nIndex0 = i;
                pThis->tEdges.nIndex1 = j;
            }
        }
    }
    return true;
}
