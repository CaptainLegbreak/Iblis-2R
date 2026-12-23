#include <xmmintrin.h>

struct HalfEdge_1407AE880
{
    signed char nTwin;                      // 0x00: from this edge to the one the other way round, in edges
    unsigned char nVertex;                  // 0x01
    unsigned char nFace;                    // 0x02
    unsigned char n03;                      // 0x03
};
struct Hull_1407AE880
{
    char unk00[0x10];
    const __m128* pVertices;                // 0x10
    const __m128* pNormals;                 // 0x18
    char unk20[8];
    const HalfEdge_1407AE880* pEdges;       // 0x28
};
struct Matrix3_1407AE880
{
    __m128 tX, tY, tZ;                      // 0x00
};
struct Query_1407AE880
{
    Matrix3_1407AE880 tRotation;            // 0x00
    char unk30[0x50];
    __m128 aCorners[3];                     // 0x80
    __m128 tNormal;                         // 0xB0
    char unkC0[0x40];
    const Hull_1407AE880* pHull;            // 0x100

    bool sub_00000001407AE880(const int* pPair) const;
};

extern const __m128 g_0000000141659F80;   // 0x0000000141659F80

// A vector as the maths library holds it.
struct Simd
{
    __m128 v;
};
__forceinline __m128 Held(__m128 v)
{
    Simd t;
    t.v = v;
    const Simd& r = t;
    return r.v;
}
inline __m128 Load(const __m128& t) { return _mm_loadu_ps(reinterpret_cast<const float*>(&t)); }
inline __m128 Rotate(const Matrix3_1407AE880& m, __m128 v)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), Load(m.tX)), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), Load(m.tY))),
        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m.tZ));
}
inline __m128 Dot(__m128 a, __m128 b)
{
    const __m128 t = _mm_mul_ps(a, b);
    const __m128 s = _mm_shuffle_ps(t, t, 0x99);
    const __m128 r = _mm_add_ss(_mm_add_ss(t, s), _mm_shuffle_ps(s, s, 0x55));
    return _mm_shuffle_ps(r, r, 0x00);
}
inline bool AllNotNegative(__m128 t) { return _mm_movemask_ps(_mm_cmple_ps(g_0000000141659F80, t)) == 15; }

// Whether an edge of the hull and an edge of the triangle cross on the sphere of directions, so that their planes can touch.
// 0x00000001407AE880
bool Query_1407AE880::sub_00000001407AE880(const int* pPair) const
{
    const HalfEdge_1407AE880* pEdge = &pHull->pEdges[pPair[1]];
    const Hull_1407AE880* const p = pHull;
    const __m128 n1 = Load(Held(p->pNormals[pEdge->nFace]));
    const __m128 n2 = Load(Held(p->pNormals[pEdge[1].nFace]));
    const __m128 v = _mm_sub_ps(Load(Held(p->pVertices[pEdge[pEdge->nTwin].nVertex])), p->pVertices[pEdge->nVertex]);
    const __m128 tFirst = Rotate(tRotation, n1);
    const __m128 tSecond = Rotate(tRotation, n2);
    const __m128 tEdge = Rotate(tRotation, v);
    const int nCorner = pPair[0];
    const __m128 tSide = _mm_sub_ps(Load(aCorners[(nCorner + 1) % 3]), aCorners[nCorner]);
    const __m128 a = Dot(tFirst, tSide);
    const __m128 b = Dot(tSecond, tSide);
    const __m128 c = Dot(tEdge, _mm_xor_ps(_mm_set1_ps(-0.0f), tNormal));
    if (AllNotNegative(_mm_mul_ps(b, a)))
        return false;
    if (AllNotNegative(_mm_mul_ps(c, a)))
        return false;
    return true;
}
