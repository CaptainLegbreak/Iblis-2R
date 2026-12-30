#include <emmintrin.h>

static const __m128 g_0000000141578340 = { 0.333333343f, 0.333333343f, 0.333333343f, 0.333333343f };   // 0x0000000141578340

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline float Length(__m128 v) { return GetX(_mm_sqrt_ss(DotScalar(v, v))); }
inline __m128 Normalize(__m128 v)
{
    const float fLength = GetX(_mm_sqrt_ss(DotScalar(v, v)));
    return _mm_mul_ps(v, _mm_set1_ps(1.0f / fLength));
}
inline float Dot3(__m128 a, __m128 b)
{
    const __m128 v = _mm_mul_ps(a, b);
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return GetX(_mm_add_ps(_mm_add_ps(x, y), z));
}
inline __m128 SetW(__m128 v, __m128 w)
{
    v = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    v = _mm_move_ss(v, w);
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
}

// A half edge of a hull.
struct HalfEdge_1407457F0
{
    unsigned char nTwin;                    // 0x00  the way to the other half: 1 or -1
    unsigned char nOrigin;                  // 0x01
    unsigned char nFace;                    // 0x02
    unsigned char nNext;                    // 0x03
};
struct Hull_1407457F0
{
    __m128 vCenter;                         // 0x00
    const __m128* pVertices;                // 0x10
    __m128* pPlanes;                        // 0x18
    const unsigned char* pFaces;            // 0x20
    const HalfEdge_1407457F0* pEdges;       // 0x28
    int nVertices;                          // 0x30
    int nPlanes;                            // 0x34
    int nEdges;                             // 0x38
    float fVolume;                          // 0x3C
    float fArea;                            // 0x40
    float fRadius;                          // 0x44
    bool bFlat;                             // 0x48
    int nIndex;                             // 0x4C

    Hull_1407457F0()
        : vCenter(_mm_setzero_ps()), pVertices(nullptr), pPlanes(nullptr), pFaces(nullptr), pEdges(nullptr), nVertices(0), nPlanes(0), nEdges(0), fVolume(0.0f), fArea(0.0f),
          fRadius(0.0f), bFlat(false), nIndex(-1)
    {
    }
    // Makes the hull of a triangle, a flat one with two faces.
    void SetTriangle(const __m128* pPoints, __m128* pSpacePlanes, const HalfEdge_1407457F0* pSpaceEdges, const unsigned char* pSpaceFaces)
    {
        nVertices = 3;
        pVertices = pPoints;
        nPlanes = 2;
        pPlanes = pSpacePlanes;
        const __m128 vA = _mm_sub_ps(pVertices[1], pVertices[0]);
        const __m128 vB = _mm_sub_ps(pVertices[2], pVertices[0]);
        __m128 vNormal = Cross(vA, vB);
        const float fLength = Length(vNormal);
        fArea = 0.5f * fLength;
        fVolume = 0.0f;
        fRadius = 0.0f;
        vNormal = Normalize(vNormal);
        pPlanes[0] = vNormal;
        pPlanes[1] = Negate(vNormal);
        vCenter = _mm_mul_ps(g_0000000141578340, _mm_add_ps(_mm_add_ps(pVertices[0], pVertices[1]), pVertices[2]));
        const __m128 vDistance = Dot(vNormal, vCenter);
        pPlanes[0] = SetW(pPlanes[0], vDistance);
        pPlanes[1] = SetW(pPlanes[1], Negate(vDistance));
        nEdges = 6;
        pEdges = pSpaceEdges;
        pFaces = pSpaceFaces;
        bFlat = true;
    }
};
struct Triangle_140742620
{
    __m128 aVertices[3];                    // 0x00
    char aUnk0x30[0x4C];                    // 0x30
    int nIndex;                             // 0x7C

    __m128 GetNormal() const { return Normalize(Cross(_mm_sub_ps(aVertices[1], aVertices[0]), _mm_sub_ps(aVertices[2], aVertices[0]))); }
};
struct ManifoldPoint_1407457F0
{
    char aUnk0x00[0x14];                    // 0x00
    int nTriangle;                          // 0x14
    char aUnk0x18[0x18];                    // 0x18
};
struct Manifold_1407457F0
{
    ManifoldPoint_1407457F0 aPoints[4];     // 0x00
    char aUnk0xC0[0x36];                    // 0xC0
    short nPoints;                          // 0xF6
};
struct Cache_140742620;
void sub_0000000140745180(Manifold_1407457F0* pManifold, Cache_140742620* pCache, const Hull_1407457F0* pA, const Hull_1407457F0* pB);   // 0x0000000140745180

// The contact of a triangle with a hull that lies on the side it faces.
// 0x0000000140742620
void sub_0000000140742620(Manifold_1407457F0* pManifold, Cache_140742620* pCache, const Triangle_140742620* pTriangle, const Hull_1407457F0* pHull)
{
    pManifold->nPoints = 0;
    const __m128 vNormal = pTriangle->GetNormal();
    const __m128 vToHull = _mm_sub_ps(pHull->vCenter, pTriangle->aVertices[0]);
    if (0.0f > Dot3(vNormal, vToHull))
        return;
    const HalfEdge_1407457F0 aEdges[6] = { { 1, 0, 0, 2 }, { 255, 1, 1, 5 }, { 1, 1, 0, 4 }, { 255, 2, 2, 1 }, { 1, 2, 0, 0 }, { 255, 0, 3, 3 } };
    const unsigned char aFaces[2] = { 0, 1 };
    Hull_1407457F0 tHull;
    __m128 aPlanes[2];
    tHull.SetTriangle(pTriangle->aVertices, aPlanes, aEdges, aFaces);
    sub_0000000140745180(pManifold, pCache, &tHull, pHull);
    for (int i = 0; i < pManifold->nPoints; ++i)
        pManifold->aPoints[i].nTriangle = pTriangle->nIndex;
}
