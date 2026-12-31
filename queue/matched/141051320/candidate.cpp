#include <emmintrin.h>

typedef __declspec(align(1)) __m128 Unaligned;   // read and written with no alignment asked
extern float g_0000000141F78F58;   // 0x0000000141F78F58

// A stream of positions, sixteen bytes each.
struct Positions_141051320
{
    const char* pData;                      // 0x00

    __m128 Get(unsigned int nIndex) const { return *(const Unaligned*)(pData + (unsigned int)(nIndex * 16)); }
};
// What a ray test needs of one triangle, packed without gaps.
struct Triangle_141051320
{
    __m128 v[4];                            // normal, first corner, both edges, the edges' dot products and determinant

    void Setup(__m128 a, __m128 b, __m128 c);
};

inline __m128 Dot3_141051320(__m128 const& a, __m128  b)
{
    const __m128 m = _mm_mul_ps(a, b);
    const __m128 y = _mm_shuffle_ps(m, m, 0x55);
    const __m128 z = _mm_movehl_ps(m, m);
    return _mm_add_ss(_mm_add_ss(m, y), z);
}
inline __m128 Cross_141051320(__m128 const& a, __m128 const& b)
{
    const __m128 t = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, 0xC9), a), _mm_mul_ps(_mm_shuffle_ps(a, a, 0xC9), b));
    return _mm_shuffle_ps(t, t, 0xC9);
}
// The reciprocal square root, one Newton step after the estimate; zero and infinity skip the correction.
inline __m128 ReciprocalSqrt_141051320(__m128 x)
{
    const __m128 r = _mm_rsqrt_ss(x);
    const __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(x, _mm_load_ss(&g_0000000141F78F58)), _mm_cmpneq_ss(x, _mm_setzero_ps()));
    const __m128 t = _mm_and_ps(tMask, _mm_mul_ss(_mm_mul_ss(x, r), r));
    return _mm_mul_ss(_mm_mul_ss(r, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), t));
}
inline __m128 Normalize_141051320(__m128 v)
{
    const __m128 r = ReciprocalSqrt_141051320(Dot3_141051320(v, v));
    return _mm_mul_ps(_mm_shuffle_ps(r, r, 0), v);
}

// Prepares every triangle of an indexed mesh for ray tests.
// 0x0000000141051320
void sub_0000000141051320(unsigned int nIndices, const unsigned int* pIndices, const Positions_141051320& tPositions, Triangle_141051320* pOut)
{
    unsigned int nTriangle = 0;
    for (unsigned int i = 0; i < nIndices; ++nTriangle, i += 3)
    {
        const __m128 a = tPositions.Get(pIndices[i + 0]);
        const __m128 b = tPositions.Get(pIndices[i + 1]);
        const __m128 c = tPositions.Get(pIndices[i + 2]);
        __m128 tEdge0 = _mm_sub_ps(b, a);
        __m128 tEdge1 = _mm_sub_ps(c, a);
        const __m128 n = Normalize_141051320(Cross_141051320(tEdge0, tEdge1));
        _mm_storeu_ps((float*)&pOut[nTriangle].v[0], _mm_shuffle_ps(n, _mm_shuffle_ps(n, a, 0x0A), 0x94));
        *(Unaligned*)&pOut[nTriangle].v[1] = _mm_shuffle_ps(a, tEdge0, 0x49);
        tEdge0 = _mm_shuffle_ps(_mm_shuffle_ps(tEdge0, tEdge1, 0x0A), tEdge1, 0x99);
                *(Unaligned*)&pOut[nTriangle].v[2] = tEdge0;
        const __m128 d00 = Dot3_141051320(tEdge0, tEdge0);
        const __m128 d01 = Dot3_141051320(tEdge1, tEdge0);
        const __m128 d11 = Dot3_141051320(tEdge1, tEdge1);
        const __m128 tDet = _mm_sub_ss(_mm_mul_ss(d00, d11), _mm_mul_ss(d01, d01));
        *(Unaligned*)&pOut[nTriangle].v[3] = _mm_unpacklo_ps(_mm_unpacklo_ps(d00, d11), _mm_unpacklo_ps(d01, tDet));
    }
}
