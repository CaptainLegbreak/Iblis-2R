#include <emmintrin.h>

extern const __m128 g_00000001415E6C50;   // 0x00000001415E6C50, 1.0f in every lane
extern const unsigned int g_00000001415E86E0[];   // 0x00000001415E86E0, the noise permutation table (doubled)

struct Vector4_140F34C50
{
    float aValues[4];
};

// Splats lane k of v into every lane.
#define SPLAT_140F34C50(v, k) _mm_shuffle_ps((v), (v), _MM_SHUFFLE((k), (k), (k), (k)))

// Value noise for four points at once. The first point is split into its lattice cell and fraction; the other three
// are offsets from it in the same cell. The four lattice corners of the cell in x and y are hashed through the
// permutation table to rows of the value table, whose first two floats are the values at z and z + 1; those are
// interpolated in x, then y, then z.
// 0x0000000140F34C50
Vector4_140F34C50 sub_0000000140F34C50(void* pUnused, const float* pValues, const __m128* pPoints)
{
    (void)pUnused;
    const unsigned int* pPerm = g_00000001415E86E0;
    const __m128 vOffset1 = _mm_sub_ps(pPoints[1], pPoints[0]);
    const __m128 vOffset2 = _mm_sub_ps(pPoints[2], pPoints[0]);
    const __m128 vOffset3 = _mm_sub_ps(pPoints[3], pPoints[0]);
    const __m128 vBase = pPoints[0];
    const __m128i vTrunc = _mm_cvttps_epi32(vBase);
    const __m128 vTruncF = _mm_cvtepi32_ps(vTrunc);
    const __m128 vBelow = _mm_cmplt_ps(vBase, vTruncF);
    const __m128i vCell = _mm_add_epi32(_mm_castps_si128(vBelow), vTrunc);
    const __m128 vFrac = _mm_add_ps(_mm_sub_ps(vBase, vTruncF), _mm_and_ps(vBelow, g_00000001415E6C50));

    const unsigned int nX = (unsigned char)_mm_cvtsi128_si64(vCell);
    const unsigned int nY = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vCell, 4));
    const unsigned int nZ = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vCell, 8));
    const __m128i vP0 = _mm_castps_si128(vFrac);
    const __m128i vP1 = _mm_castps_si128(_mm_add_ps(vOffset1, vFrac));
    const __m128i vP2 = _mm_castps_si128(_mm_add_ps(vOffset2, vFrac));
    const __m128i vP3 = _mm_castps_si128(_mm_add_ps(vOffset3, vFrac));
    const __m128 vLo01 = _mm_castsi128_ps(_mm_unpacklo_epi32(vP0, vP1));
    const __m128 vLo23 = _mm_castsi128_ps(_mm_unpacklo_epi32(vP2, vP3));
    const __m128 vHi01 = _mm_castsi128_ps(_mm_unpackhi_epi32(vP0, vP1));
    const __m128 vHi23 = _mm_castsi128_ps(_mm_unpackhi_epi32(vP2, vP3));
    const __m128 vRow0 = _mm_movelh_ps(vLo01, vLo23);
    const __m128 vRow1 = _mm_movehl_ps(vLo23, vLo01);
    const __m128 vRow2 = _mm_movelh_ps(vHi01, vHi23);


    const unsigned int nA = pPerm[nX] + nY;
    const unsigned int nB = pPerm[nX + 1] + nY;
    const __m128 vV00 = _mm_loadu_ps(&pValues[pPerm[nA] + nZ]);
    const __m128 vV01 = _mm_loadu_ps(&pValues[pPerm[nA + 1] + nZ]);
    const __m128 vV10 = _mm_loadu_ps(&pValues[pPerm[nB] + nZ]);
    const __m128 vV11 = _mm_loadu_ps(&pValues[pPerm[nB + 1] + nZ]);

    const __m128 vDelta0 = _mm_sub_ps(vV10, vV00);
    const __m128 vLow0 = _mm_add_ps(_mm_mul_ps(SPLAT_140F34C50(vDelta0, 0), vRow0), SPLAT_140F34C50(vV00, 0));
    const __m128 vHigh0 = _mm_add_ps(_mm_mul_ps(SPLAT_140F34C50(vDelta0, 1), vRow0), SPLAT_140F34C50(vV00, 1));
    const __m128 vDelta1 = _mm_sub_ps(vV11, vV01);
    const __m128 vLow1 = _mm_add_ps(_mm_mul_ps(SPLAT_140F34C50(vDelta1, 0), vRow0), SPLAT_140F34C50(vV01, 0));
    const __m128 vHigh1 = _mm_add_ps(_mm_mul_ps(SPLAT_140F34C50(vDelta1, 1), vRow0), SPLAT_140F34C50(vV01, 1));

    const __m128 vLow = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(vLow1, vLow0), vRow1), vLow0);
    const __m128 vHigh = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(vHigh1, vHigh0), vRow1), vHigh0);

    Vector4_140F34C50 tResult;
    _mm_storeu_ps(tResult.aValues, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(vHigh, vLow), vRow2), vLow));
    return tResult;
}
