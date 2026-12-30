#include <xmmintrin.h>

static const __m128 g_0000000141578340 = { 0.333333343f, 0.333333343f, 0.333333343f, 0.333333343f };   // 0x0000000141578340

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
inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
// a where vLeft is greater than vRight, b elsewhere.
inline __m128 SelectGreater(__m128 vLeft, __m128 vRight, __m128 a, __m128 b)
{
    const __m128 vMask = _mm_cmplt_ps(vRight, vLeft);
    return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b));
}
inline __m128 Normalize(__m128 v)
{
    __m128 t = DotScalar(v, v);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 SetW(__m128 v, __m128 w)
{
    v = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    v = _mm_move_ss(v, w);
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
}
// The plane through a point.
inline __m128 MakePlane(__m128 vNormal, __m128 vPoint) { return SetW(vNormal, Dot(vNormal, vPoint)); }

struct Triangle_14071C980
{
    __m128 aPoints[3];                      // 0x00
    __m128 aNeighbors[3];                   // 0x30
    char aUnk0x60[0x18];                    // 0x60
    unsigned char aHasNeighbor[3];          // 0x78
};
struct Prism_14071C980
{
    __m128 aPoints[3];                      // 0x00
    __m128 aPlanes[4];                      // 0x30
    __m128 vCenter;                         // 0x70
};

// The plane at an edge of the triangle: the one that the neighbor beyond the edge gives, or the triangle's own
// turned round where there is none or where the neighbor bends inwards.
inline __m128 MakeEdgeNormal(__m128 vPoint, __m128 vNeighbor, __m128 vEdge, __m128 vNormal, __m128 vSlop)
{
    const __m128 vDistance = Dot(_mm_sub_ps(vNeighbor, vPoint), vNormal);
    const __m128 vSide = Normalize(Cross(_mm_sub_ps(vNeighbor, vPoint), vEdge));
    return SelectGreater(vDistance, vSlop, vNormal, vSide);
}

// Makes the planes of a triangle's face and of its three edges.
// 0x000000014071C980
void sub_000000014071C980(Prism_14071C980* pPrism, const Triangle_14071C980* pTriangle)
{
    const __m128 vSlop = _mm_set1_ps(1.1920929e-06f);
    const __m128 a = pTriangle->aPoints[0];
    const __m128 b = pTriangle->aPoints[1];
    const __m128 c = pTriangle->aPoints[2];
    const __m128 ab = _mm_sub_ps(b, a);
    const __m128 bc = _mm_sub_ps(c, b);
    const __m128 ca = _mm_sub_ps(a, c);
    const __m128 vNormal = Normalize(Cross(ab, bc));
    pPrism->aPlanes[0] = MakePlane(vNormal, a);
    const __m128 vNeighbor0 = pTriangle->aNeighbors[0];
    const __m128 vNeighbor1 = pTriangle->aNeighbors[1];
    const __m128 vNeighbor2 = pTriangle->aNeighbors[2];
    if (pTriangle->aHasNeighbor[0] == 1)
    {
        pPrism->aPlanes[1] = MakeEdgeNormal(a, vNeighbor0, ab, vNormal, vSlop);
        pPrism->aPlanes[1] = MakePlane(pPrism->aPlanes[1], a);
    }
    else
    {
        pPrism->aPlanes[1] = Negate(vNormal);
        pPrism->aPlanes[1] = MakePlane(pPrism->aPlanes[1], a);
    }
    if (pTriangle->aHasNeighbor[1] == 1)
    {
        pPrism->aPlanes[2] = MakeEdgeNormal(b, vNeighbor1, bc, vNormal, vSlop);
        pPrism->aPlanes[2] = MakePlane(pPrism->aPlanes[2], b);
    }
    else
    {
        pPrism->aPlanes[2] = Negate(vNormal);
        pPrism->aPlanes[2] = MakePlane(pPrism->aPlanes[2], b);
    }
    if (pTriangle->aHasNeighbor[2] == 1)
    {
        pPrism->aPlanes[3] = MakeEdgeNormal(c, vNeighbor2, ca, vNormal, vSlop);
        pPrism->aPlanes[3] = MakePlane(pPrism->aPlanes[3], c);
    }
    else
    {
        pPrism->aPlanes[3] = Negate(vNormal);
        pPrism->aPlanes[3] = MakePlane(pPrism->aPlanes[3], c);
    }
    pPrism->aPoints[0] = a;
    pPrism->aPoints[1] = b;
    pPrism->aPoints[2] = c;
    pPrism->vCenter = _mm_mul_ps(g_0000000141578340, _mm_add_ps(_mm_add_ps(a, b), c));
}
