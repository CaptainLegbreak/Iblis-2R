// Sine and cosine of four floats at once: reduces the angle to an octant pair (Cody and Waite's three-part pi/4), then
// evaluates both polynomials and picks and signs them by octant.
#include <emmintrin.h>
extern const __m128 g_00000001416CE7A0;   // 0x00000001416CE7A0: 4/pi and -pi/4 in three parts
extern const __m128 g_00000001416CE7B0;   // 0x00000001416CE7B0: the sine's three coefficients, -0.5
extern const __m128 g_00000001416CE7C0;   // 0x00000001416CE7C0: the cosine's three coefficients, 2^23
extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60: every bit but the sign
extern const __m128 g_00000001416CEA70;   // 0x00000001416CEA70: the sign bit
extern const __m128 g_00000001416CEAD0;   // 0x00000001416CEAD0: 1.0

#define SPLAT(v, i) _mm_shuffle_ps(v, v, _MM_SHUFFLE(i, i, i, i))

// 0x0000000140F16120
void sub_0000000140F16120(const float* pAngle, float* pSin, float* pCos)
{
    const __m128 vX = _mm_loadu_ps(pAngle);
    const __m128 vRange = g_00000001416CE7A0;
    const __m128 vAbs = _mm_and_ps(vX, g_00000001416CEA60);
    const __m128i vOne = _mm_set1_epi32(1);
    __m128i vJ = _mm_cvttps_epi32(_mm_mul_ps(SPLAT(vRange, 0), vAbs));
    vJ = _mm_castps_si128(_mm_andnot_ps(_mm_castsi128_ps(vOne), _mm_castsi128_ps(_mm_add_epi32(vJ, vOne))));
    const __m128 vY = _mm_cvtepi32_ps(vJ);
    const __m128i vSinFlip = _mm_slli_epi32(vJ, 29);
    __m128 vR = _mm_add_ps(_mm_mul_ps(SPLAT(vRange, 1), vY), vAbs);
    vR = _mm_add_ps(vR, _mm_mul_ps(SPLAT(vRange, 2), vY));
    vR = _mm_add_ps(vR, _mm_mul_ps(SPLAT(vRange, 3), vY));
    const __m128 vC = g_00000001416CE7C0;
    vR = _mm_and_ps(vR, _mm_cmplt_ps(vAbs, SPLAT(vC, 3)));
    const __m128 vSwap = _mm_xor_ps(_mm_castsi128_ps(_mm_set1_epi32(-1)), _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(_mm_and_ps(_mm_castsi128_ps(_mm_set1_epi32(2)), _mm_castsi128_ps(vJ))), _mm_setzero_si128())));
    const __m128i vCosFlip = _mm_slli_epi32(_mm_sub_epi32(vJ, _mm_set1_epi32(2)), 29);
    const __m128 vZ = _mm_mul_ps(vR, vR);
    __m128 vCos = _mm_add_ps(_mm_mul_ps(SPLAT(vC, 0), vZ), SPLAT(vC, 1));
    vCos = _mm_add_ps(_mm_mul_ps(vCos, vZ), SPLAT(vC, 2));
    vCos = _mm_mul_ps(vCos, _mm_mul_ps(vZ, vZ));
    const __m128 vS = g_00000001416CE7B0;
    vCos = _mm_add_ps(vCos, _mm_add_ps(_mm_mul_ps(SPLAT(vS, 3), vZ), g_00000001416CEAD0));
    __m128 vSin = _mm_add_ps(_mm_mul_ps(SPLAT(vS, 0), vZ), SPLAT(vS, 1));
    vSin = _mm_add_ps(_mm_mul_ps(vSin, vZ), SPLAT(vS, 2));
    vSin = _mm_add_ps(_mm_mul_ps(vSin, _mm_mul_ps(vZ, vR)), vR);
    const __m128 vSinOut = _mm_or_ps(_mm_andnot_ps(vSwap, vSin), _mm_and_ps(vSwap, vCos));
    const __m128 vCosOut = _mm_or_ps(_mm_and_ps(vSwap, vSin), _mm_andnot_ps(vSwap, vCos));
    const __m128 vSign = g_00000001416CEA70;
    _mm_storeu_ps(pSin, _mm_xor_ps(vSinOut, _mm_and_ps(_mm_xor_ps(vX, _mm_castsi128_ps(vSinFlip)), vSign)));
    _mm_storeu_ps(pCos, _mm_xor_ps(vCosOut, _mm_andnot_ps(_mm_castsi128_ps(vCosFlip), vSign)));
}
