#include <emmintrin.h>

struct Vector_140F17210
{
    __m128 v;
};

extern const __m128 g_00000001418261A0;   // 0x00000001418261A0

// Estimated atan2(y, x) in the first lane: a short odd polynomial on y/x (or on -x/y when |y/x| > 1), then the
// quadrant offsets for x <= 0 and the x == 0 case.
// 0x0000000140F17210
Vector_140F17210 sub_0000000140F17210(Vector_140F17210 tY, Vector_140F17210 tX)
{
    const __m128 vHalfPi = _mm_set_ss(1.5707964f);
    const __m128 vOne = _mm_set_ss(1.0f);
    const __m128 vSign = _mm_castsi128_ps(_mm_cvtsi32_si128((int)0x80000000));
    const __m128 vZero = _mm_setzero_ps();

    __m128 vX = tX.v;
    __m128 vY = tY.v;
    __m128 vXNonZero = _mm_cmpneq_ss(vX, vZero);
    __m128 vXNonPositive = _mm_cmple_ss(vX, vZero);
    __m128 vYHalfPi = _mm_or_ps(_mm_and_ps(vY, vSign), vHalfPi);
    __m128 vRatio = _mm_div_ss(vY, vX);
    __m128 vAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(vRatio), 1), 1));
    __m128 vSmall = _mm_cmple_ss(vAbs, vOne);
    __m128 vRecip = _mm_rcp_ss(_mm_sub_ss(_mm_setzero_ps(), vRatio));
    __m128 vT = _mm_or_ps(_mm_andnot_ps(vSmall, vRecip), _mm_and_ps(vRatio, vSmall));
    __m128 vOffset = _mm_and_ps(_mm_or_ps(_mm_and_ps(_mm_cmple_ss(vRatio, vOne), vSign), vHalfPi),
                                _mm_xor_ps(vSmall, g_00000001418261A0));
    __m128 vQuadrant = _mm_and_ps(_mm_add_ss(vYHalfPi, _mm_and_ps(vYHalfPi, vXNonZero)), vXNonPositive);

    __m128 vT2 = _mm_mul_ss(vT, vT);
    __m128 vPoly = _mm_mul_ss(_mm_set_ss(0.087292947f), vT2);
    vPoly = _mm_add_ss(vPoly, _mm_set_ss(-0.30189478f));
    vPoly = _mm_mul_ss(vPoly, vT2);
    vPoly = _mm_add_ss(vPoly, vOne);
    vPoly = _mm_mul_ss(vPoly, vT);

    Vector_140F17210 tResult;
    tResult.v = _mm_add_ss(_mm_and_ps(_mm_add_ss(vOffset, vPoly), vXNonZero), vQuadrant);
    return tResult;
}
