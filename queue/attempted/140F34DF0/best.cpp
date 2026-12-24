// Tri-linear value noise for four points at once: the lattice cell comes from the first point, the other three are
// taken relative to it.
#include <emmintrin.h>

extern const unsigned int g_00000001415E86E0[];   // 0x00000001415E86E0

struct Vector_140F34DF0
{
    __m128 v;
};

struct Points_140F34DF0
{
    __m128 aPoints[4];                      // 0x00
};

inline __m128 Smooth_140F34DF0(__m128 t)
{
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(3.0f), _mm_add_ps(t, t)), _mm_mul_ps(t, t));
}

inline __m128 Lerp_140F34DF0(__m128 a, __m128 b, __m128 t)
{
    return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, a), t), a);
}

// 0x0000000140F34DF0
Vector_140F34DF0 sub_0000000140F34DF0(const void* pUnused, const float* pValues, const Points_140F34DF0& tPoints)
{
    __m128 p0 = tPoints.aPoints[0];
    __m128i vTrunc = _mm_cvttps_epi32(p0);
    __m128 vFloor = _mm_cvtepi32_ps(vTrunc);
    __m128i vCell = _mm_add_epi32(_mm_castps_si128(_mm_cmplt_ps(p0, vFloor)), vTrunc);
    __m128 f0 = _mm_add_ps(_mm_sub_ps(p0, vFloor), _mm_and_ps(_mm_cmplt_ps(p0, vFloor), _mm_set1_ps(1.0f)));
    __m128 f1 = _mm_add_ps(_mm_sub_ps(tPoints.aPoints[1], tPoints.aPoints[0]), f0);
    __m128 f2 = _mm_add_ps(_mm_sub_ps(tPoints.aPoints[2], tPoints.aPoints[0]), f0);
    __m128 f3 = _mm_add_ps(_mm_sub_ps(tPoints.aPoints[3], tPoints.aPoints[0]), f0);

    __m128i xy01 = _mm_unpacklo_epi32(_mm_castps_si128(f0), _mm_castps_si128(f1));
    __m128i zw01 = _mm_unpackhi_epi32(_mm_castps_si128(f0), _mm_castps_si128(f1));
    __m128i xy23 = _mm_unpacklo_epi32(_mm_castps_si128(f2), _mm_castps_si128(f3));
    __m128i zw23 = _mm_unpackhi_epi32(_mm_castps_si128(f2), _mm_castps_si128(f3));
    __m128 vX = _mm_movelh_ps(_mm_castsi128_ps(xy01), _mm_castsi128_ps(xy23));
    __m128 vY = _mm_movehl_ps(_mm_castsi128_ps(xy23), _mm_castsi128_ps(xy01));
    __m128 vZ = _mm_movelh_ps(_mm_castsi128_ps(zw01), _mm_castsi128_ps(zw23));

    __m128 vSx = Smooth_140F34DF0(vX);
    __m128 vSy = Smooth_140F34DF0(vY);
    __m128 vSz = Smooth_140F34DF0(vZ);
    unsigned char nX = (unsigned char)_mm_cvtsi128_si64(vCell);
    unsigned char nY = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vCell, 4));
    unsigned char nZ = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vCell, 8));

    unsigned int nA = g_00000001415E86E0[nX] + nY;
    unsigned int nB = g_00000001415E86E0[nX + 1] + nY;
    __m128 v00 = _mm_loadu_ps(&pValues[g_00000001415E86E0[nA] + nZ]);
    __m128 v01 = _mm_loadu_ps(&pValues[g_00000001415E86E0[nA + 1] + nZ]);
    __m128 v10 = _mm_loadu_ps(&pValues[g_00000001415E86E0[nB] + nZ]);
    __m128 v11 = _mm_loadu_ps(&pValues[g_00000001415E86E0[nB + 1] + nZ]);

    __m128 d0 = _mm_sub_ps(v10, v00);
    __m128 d1 = _mm_sub_ps(v11, v01);
    __m128 x00 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d0, d0, 0x00), vSx), _mm_shuffle_ps(v00, v00, 0x00));
    __m128 x01 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d0, d0, 0x55), vSx), _mm_shuffle_ps(v00, v00, 0x55));
    __m128 x10 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d1, d1, 0x00), vSx), _mm_shuffle_ps(v01, v01, 0x00));
    __m128 x11 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(d1, d1, 0x55), vSx), _mm_shuffle_ps(v01, v01, 0x55));
    __m128 y0 = Lerp_140F34DF0(x00, x10, vSy);
    __m128 y1 = Lerp_140F34DF0(x01, x11, vSy);
    Vector_140F34DF0 tResult;
    tResult.v = Lerp_140F34DF0(y0, y1, vSz);
    return tResult;
}
