// Value noise for four points at once: the lattice cell comes from the first point, the other three are taken
// relative to it. Perlin's permutation table hashes the corners; each corner value is read with its neighbour along z.
#include <emmintrin.h>

extern const __m128 g_00000001415E6C50;   // 0x00000001415E6C50
extern const unsigned int g_00000001415E86E0[];   // 0x00000001415E86E0

struct Vector4_140F34C50
{
    __m128 v;

    Vector4_140F34C50() {}
    Vector4_140F34C50(__m128 a) { v = a; }
};

__forceinline Vector4_140F34C50 Sub_140F34C50(const Vector4_140F34C50& a, Vector4_140F34C50 b)
{
    return Vector4_140F34C50(_mm_sub_ps(a.v, b.v));
}

__forceinline Vector4_140F34C50 Add_140F34C50(const Vector4_140F34C50& a, const Vector4_140F34C50& b)
{
    return Vector4_140F34C50(_mm_add_ps(a.v, b.v));
}

// The fraction of each lane and the lattice cell below it (floor as whole numbers)
struct FloorResult_140F34C50
{
    __m128 vFraction;
    __m128i vCell;

    FloorResult_140F34C50() {}
};

__forceinline FloorResult_140F34C50 Split_140F34C50(const __m128& v)
{
    const __m128i vWhole = _mm_cvttps_epi32(v);
    const __m128 vFloor = _mm_cvtepi32_ps(vWhole);
    const __m128 vBelow = _mm_cmplt_ps(v, vFloor);

    FloorResult_140F34C50 tResult;
    tResult.vCell = _mm_add_epi32(_mm_castps_si128(vBelow), vWhole);
    tResult.vFraction = _mm_add_ps(_mm_sub_ps(v, vFloor), _mm_and_ps(vBelow, g_00000001415E6C50));
    return tResult;
}

struct Points_140F34C50
{
    Vector4_140F34C50 aPoints[4];           // 0x00
};

// 0x0000000140F34C50
Vector4_140F34C50 sub_0000000140F34C50(const void* pUnused, const float* pValues, const Points_140F34C50& t)
{
    const unsigned int* P = g_00000001415E86E0;

    const FloorResult_140F34C50 s = Split_140F34C50(t.aPoints[0].v);
    Vector4_140F34C50 f2 = Add_140F34C50(Sub_140F34C50(t.aPoints[2], t.aPoints[0]), Vector4_140F34C50(s.vFraction));
    Vector4_140F34C50 f3 = Add_140F34C50(Sub_140F34C50(t.aPoints[3], t.aPoints[0]), Vector4_140F34C50(s.vFraction));
    unsigned int nY = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(s.vCell, 4));
    Vector4_140F34C50 f1 = Add_140F34C50(Sub_140F34C50(t.aPoints[1], t.aPoints[0]), Vector4_140F34C50(s.vFraction));
    unsigned int nZ = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(s.vCell, 8));
    __m128i xy23 = _mm_unpacklo_epi32(_mm_castps_si128(f2.v), _mm_castps_si128(f3.v));
    __m128i zw23 = _mm_unpackhi_epi32(_mm_castps_si128(f2.v), _mm_castps_si128(f3.v));
    unsigned long long nX = (unsigned char)_mm_cvtsi128_si64(s.vCell);
    __m128 f0 = s.vFraction;
    __m128i xy01 = _mm_unpacklo_epi32(_mm_castps_si128(f0), _mm_castps_si128(f1.v));
    __m128 vX = _mm_movelh_ps(_mm_castsi128_ps(xy01), _mm_castsi128_ps(xy23));
    __m128i zw01 = _mm_unpackhi_epi32(_mm_castps_si128(f0), _mm_castps_si128(f1.v));
    __m128 vY = _mm_movehl_ps(_mm_castsi128_ps(xy23), _mm_castsi128_ps(xy01));
    unsigned int nA = P[nX] + nY;
    __m128 vZ = _mm_movelh_ps(_mm_castsi128_ps(zw01), _mm_castsi128_ps(zw23));
    unsigned int nB = P[nX + 1] + nY;
    __m128 v11 = _mm_loadu_ps(&pValues[P[nB + 1] + nZ]);
    __m128 v10 = _mm_loadu_ps(&pValues[P[nB] + nZ]);
    __m128 v00 = _mm_loadu_ps(&pValues[P[nA] + nZ]);
    __m128 v01 = _mm_loadu_ps(&pValues[P[nA + 1] + nZ]);
    __m128 d0 = _mm_sub_ps(v10, v00);
    __m128 d1 = _mm_sub_ps(v11, v01);
    __m128 x11 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d1, d1, 0x55), vX), _mm_shuffle_ps(v01, v01, 0x55));
    __m128 x00 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d0, d0, 0x00), vX), _mm_shuffle_ps(v00, v00, 0x00));
    __m128 x01 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d0, d0, 0x55), vX), _mm_shuffle_ps(v00, v00, 0x55));
    __m128 y1 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(x11, x01), vY), x01);
    __m128 x10 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d1, d1, 0x00), vX), _mm_shuffle_ps(v01, v01, 0x00));
    __m128 y0 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(x10, x00), vY), x00);

    // along x, then y, then z
    return Vector4_140F34C50(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(y1, y0), vZ), y0));
}
