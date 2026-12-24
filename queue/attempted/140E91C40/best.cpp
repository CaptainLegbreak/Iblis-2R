// Sine and cosine of the first component of a vector, splatted to all four lanes (Cephes single-precision
// reduction by pi/4 octants, then the two minimax polynomials).
#include <intrin.h>

struct Float4_140E91C40
{
    float x, y, z, w;
};

extern const __m128 g_00000001415E6840;   // 0x00000001415E6840
extern const __m128 g_00000001415E6850;   // 0x00000001415E6850
extern const __m128 g_00000001415E6860;   // 0x00000001415E6860
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10

#define SPLAT_140E91C40(v, i) _mm_shuffle_ps((v), (v), _MM_SHUFFLE(i, i, i, i))

// 0x0000000140E91C40
void sub_0000000140E91C40(const Float4_140E91C40* pAngle, Float4_140E91C40* pSin, Float4_140E91C40* pCos)
{
    const __m128 vReduce = g_00000001415E6840;
    __m128 x = _mm_loadu_ps(&pAngle->x);
    x = SPLAT_140E91C40(x, 0);
    __m128 ax = _mm_and_ps(x, _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF)));

    __m128i j = _mm_cvttps_epi32(_mm_mul_ps(SPLAT_140E91C40(vReduce, 0), ax));
    j = _mm_add_epi32(j, _mm_set1_epi32(1));
    j = _mm_andnot_si128(_mm_set1_epi32(1), j);
    __m128 y = _mm_cvtepi32_ps(j);

    __m128 r = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(SPLAT_140E91C40(vReduce, 1), y), ax),
                                     _mm_mul_ps(SPLAT_140E91C40(vReduce, 2), y)),
                          _mm_mul_ps(SPLAT_140E91C40(vReduce, 3), y));

    const __m128 vCos = g_00000001415E6860;
    const __m128 vInRange = _mm_cmplt_ps(ax, SPLAT_140E91C40(vCos, 3));
    const __m128i jSin = _mm_slli_epi32(j, 29);
    const __m128 vPolyMask = _mm_xor_ps(_mm_castsi128_ps(_mm_set1_epi32(-1)),
                                        _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(j, _mm_set1_epi32(2)), _mm_setzero_si128())));
    const __m128i jCos = _mm_slli_epi32(_mm_sub_epi32(j, _mm_set1_epi32(2)), 29);
    r = _mm_and_ps(r, vInRange);

    const __m128 z = _mm_mul_ps(r, r);
    __m128 vCosY = _mm_add_ps(_mm_mul_ps(SPLAT_140E91C40(vCos, 0), z), SPLAT_140E91C40(vCos, 1));
    vCosY = _mm_add_ps(_mm_mul_ps(vCosY, z), SPLAT_140E91C40(vCos, 2));
    const __m128 vSinCoef = g_00000001415E6850;
    vCosY = _mm_mul_ps(vCosY, _mm_mul_ps(z, z));
    vCosY = _mm_add_ps(vCosY, _mm_add_ps(_mm_mul_ps(SPLAT_140E91C40(vSinCoef, 3), z), _mm_set1_ps(1.0f)));

    __m128 vSinY = _mm_add_ps(_mm_mul_ps(SPLAT_140E91C40(vSinCoef, 0), z), SPLAT_140E91C40(vSinCoef, 1));
    vSinY = _mm_add_ps(_mm_mul_ps(vSinY, z), SPLAT_140E91C40(vSinCoef, 2));
    vSinY = _mm_add_ps(_mm_mul_ps(vSinY, _mm_mul_ps(z, r)), r);

    const __m128 vSign = g_00000001415E6C10;
    const __m128 vSinSign = _mm_and_ps(_mm_xor_ps(_mm_castsi128_ps(jSin), x), vSign);
    const __m128 vCosSign = _mm_andnot_ps(_mm_castsi128_ps(jCos), vSign);
    const __m128 vSin = _mm_or_ps(_mm_andnot_ps(vPolyMask, vSinY), _mm_and_ps(vCosY, vPolyMask));
    const __m128 vCosR = _mm_or_ps(_mm_andnot_ps(vPolyMask, vCosY), _mm_and_ps(vSinY, vPolyMask));
    _mm_storeu_ps(&pSin->x, _mm_xor_ps(vSin, vSinSign));
    _mm_storeu_ps(&pCos->x, _mm_xor_ps(vCosR, vCosSign));
}
