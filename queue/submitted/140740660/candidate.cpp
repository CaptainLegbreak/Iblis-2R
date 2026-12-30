#include <emmintrin.h>

static const __m128 g_0000000141578B90 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578B90
static const __m128 g_0000000141578B70 = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f };   // 0x0000000141578B70
static const __m128 g_00000001415781E0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415781E0
static const __m128 g_0000000141577EA0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577EA0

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
struct Hull_140740660
{
    __m128 vCenter;                         // 0x00
    const __m128* pVertices;                // 0x10
    const __m128* pPlanes;                  // 0x18
    const unsigned char* pFaces;            // 0x20
    const HalfEdge_1407457F0* pEdges;       // 0x28
    int nVertices;                          // 0x30
    int nFaces;                             // 0x34
    int nEdges;                             // 0x38

    __m128 GetPlane(int nFace) const { return pPlanes[nFace]; }
    __m128 GetOrigin(int nEdge) const { return pVertices[pEdges[nEdge].nOrigin]; }
    __m128 GetDirection(int nEdge) const
    {
        const HalfEdge_1407457F0* const pEdge = pEdges + nEdge;
        const HalfEdge_1407457F0* const pTwin = pEdge + pEdge->nTwin;
        return _mm_sub_ps(pVertices[pTwin->nOrigin], pVertices[pEdge->nOrigin]);
    }
};
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
// The axis along which two shapes are furthest apart, or overlap least.
struct Axis_140740660
{
    __m128 vNormal;                         // 0x00
    __m128 vSeparation;                     // 0x10
    int nIndexA;                            // 0x20
    int nIndexB;                            // 0x24
    int nType;                              // 0x28

    void Init()
    {
        vNormal = g_0000000141578B90;
        vSeparation = Negate(g_0000000141578B70);
        nIndexA = -1;
        nIndexB = -1;
        nType = 0;
    }
};
// What to try first the next time.
struct Cache_140740660
{
    float fSeparation;                      // 0x00
    unsigned char nIndexA;                  // 0x04
    unsigned char nIndexB;                  // 0x05
    unsigned char nType;                    // 0x06
};
struct TriangleHull_140740660
{
    Transform_1406F1550 tHull;              // 0x000
    char aUnk0x040[0x40];                   // 0x040
    __m128 aPoints[3];                      // 0x080
    __m128 aPlanes[4];                      // 0x0B0
    __m128 vCenter;                         // 0x0F0
    const Hull_140740660* pHull;            // 0x100
    __m128 vRadius;                         // 0x110
    char aUnk0x120[0x40];                   // 0x120
    Axis_140740660 tEdgeAxis;               // 0x160
};

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 z = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(_mm_add_ss(v, y), z);
}
// The same through pointers: the compiler then works it out in each round, though neither changes in the loop.
inline __m128 Dot(const __m128* a, const __m128* b)
{
    __m128 v = _mm_mul_ps(*a, *b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, t);
    return _mm_shuffle_ps(v, v, 0);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }
inline bool IsNotNegative(__m128 v) { return _mm_movemask_ps(_mm_cmple_ps(g_00000001415781E0, v)) == 15; }
inline bool IsNotZero(__m128 v) { return GetX(Dot(v, v)) > 1.17549435e-35f; }
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(r, _mm_mul_ps(y, t.vY));
    return _mm_add_ps(r, _mm_mul_ps(t.vZ, z));
}
inline __m128 TransformPoint(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_add_ps(_mm_mul_ps(t.vX, x), t.vPosition);
    r = _mm_add_ps(_mm_mul_ps(t.vY, y), r);
    return _mm_add_ps(_mm_mul_ps(t.vZ, z), r);
}

// Tries the axes that an edge of a triangle and an edge of a hull span: keeps the one along which the two are
// furthest apart; false, with the edges noted in the cache, as soon as an axis has a gap.
// 0x0000000140740660
bool sub_0000000140740660(TriangleHull_140740660* pThis, Cache_140740660* pCache)
{
    pThis->tEdgeAxis.Init();
    const __m128 vBack = Negate(pThis->aPlanes[0]);
    __m128 aEdges[3];
    aEdges[0] = _mm_sub_ps(pThis->aPoints[1], pThis->aPoints[0]);
    aEdges[1] = _mm_sub_ps(pThis->aPoints[2], pThis->aPoints[1]);
    aEdges[2] = _mm_sub_ps(pThis->aPoints[0], pThis->aPoints[2]);
    const int nEdges = pThis->pHull->nEdges;
    for (int i = 0; i < nEdges; i += 2)
    {
        const HalfEdge_1407457F0* const pEdge = &pThis->pHull->pEdges[i];
        const HalfEdge_1407457F0* const pTwin = pEdge + 1;
        __m128 vNormal0 = pThis->pHull->GetPlane(pEdge->nFace);
        __m128 vNormal1 = pThis->pHull->GetPlane(pTwin->nFace);
        __m128 vEdge = pThis->pHull->GetDirection(i);
        vNormal0 = Rotate(pThis->tHull, vNormal0);
        vNormal1 = Rotate(pThis->tHull, vNormal1);
        const __m128 vEdge0 = vEdge;
        vEdge = Rotate(pThis->tHull, vEdge0);
        __m128 vEdge1 = vEdge;
        for (int j = 0; j < 3; ++j)
        {
            const __m128 vSide = aEdges[j];
            __m128 vCosine0 = Dot(vNormal0, vSide);
            __m128 vCosine1 = Dot(vNormal1, vSide);
            __m128 vCosine2 = Dot(&vBack, &vEdge);
            __m128 a = _mm_mul_ps(vCosine1, vCosine0);
            __m128 b = _mm_mul_ps(vCosine0, vCosine2);
            if (IsNotNegative(_mm_max_ps(a, b)))
                continue;
            __m128 vAxis = Cross(vSide, vEdge);
            if (!IsNotZero(vAxis))
                continue;
            vAxis = Normalize(vAxis);
            const __m128 vPoint = pThis->aPoints[j];
            const __m128 vVertex = pThis->pHull->GetOrigin(i);
            const __m128 vOut0 = _mm_sub_ps(vPoint, pThis->vCenter);
            const __m128 vOut1 = Rotate(pThis->tHull, _mm_sub_ps(vVertex, pThis->pHull->vCenter));
            const __m128 vSign0 = Dot(vAxis, vOut0);
            const __m128 vSign1 = Dot(vAxis, vOut1);
            a = _mm_cmpgt_ps(Abs(vSign0), Abs(vSign1));
            b = _mm_cmplt_ps(vSign0, g_0000000141578B90);
            const __m128 vFlip = _mm_or_ps(_mm_and_ps(b, a), _mm_andnot_ps(a, _mm_cmplt_ps(g_0000000141578B90, vSign1)));
            vAxis = Select(vFlip, Negate(vAxis), vAxis);
            const __m128 vSeparation = _mm_sub_ps(Dot(vAxis, _mm_sub_ps(TransformPoint(pThis->tHull, vVertex), vPoint)), pThis->vRadius);
            if (IsGreater(vSeparation, g_0000000141577EA0))
            {
                pCache->nType = 3;
                pCache->fSeparation = GetX(vSeparation);
                pCache->nIndexA = static_cast<unsigned char>(j);
                pCache->nIndexB = static_cast<unsigned char>(i);
                return false;
            }
            if (IsGreater(vSeparation, pThis->tEdgeAxis.vSeparation))
            {
                pThis->tEdgeAxis.nType = 3;
                pThis->tEdgeAxis.vSeparation = vSeparation;
                pThis->tEdgeAxis.nIndexA = j;
                pThis->tEdgeAxis.nIndexB = i;
            }
        }
    }
    return true;
}
