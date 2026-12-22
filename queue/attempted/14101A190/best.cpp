#include <emmintrin.h>

struct V4_14101A190 { float x, y, z, w; };
extern const __m128 g_00000001416CEA80;     // 0x00000001416CEA80 the mask that keeps x, y and z

struct Points_14101A190
{
    const V4_14101A190* pData;                    // 0x00
    unsigned int nCount;                    // 0x08
};

struct Counter_14101A190
{
    float flRadiusSquared;                  // 0x00
    int nInside;                            // 0x04
};

// Counts the points that lie closer to a centre than the radius, four at a time and then one by one.
// 0x000000014101A190
void sub_000000014101A190(Counter_14101A190* pCounter, const V4_14101A190* pCentre, const Points_14101A190* pPoints)
{
    const __m128 vR = _mm_load_ps1(&pCounter->flRadiusSquared);
    __m128i vCount = _mm_setzero_si128();
    const __m128* const pBegin = (const __m128*)pPoints->pData;
    const __m128* const pEnd = pBegin + pPoints->nCount;
    const __m128* p = pBegin;
    const __m128 vCentre = *(const __m128*)pCentre;
    const __m128 vX = _mm_shuffle_ps(vCentre, vCentre, 0x00);
    const __m128 vY = _mm_shuffle_ps(vCentre, vCentre, 0x55);
    const __m128 vZ = _mm_shuffle_ps(vCentre, vCentre, 0xAA);
    const __m128* const pLast = pEnd - 4;
    for (; p <= pLast; p += 4)
    {
        const __m128i a = _mm_castps_si128(p[0]), b = _mm_castps_si128(p[1]), c = _mm_castps_si128(p[2]), d = _mm_castps_si128(p[3]);
        const __m128 hab = _mm_castsi128_ps(_mm_unpackhi_epi32(a, b));
        const __m128 lcd = _mm_castsi128_ps(_mm_unpacklo_epi32(c, d));
        const __m128 lab = _mm_castsi128_ps(_mm_unpacklo_epi32(a, b));
        const __m128 hcd = _mm_castsi128_ps(_mm_unpackhi_epi32(c, d));
        const __m128 x = _mm_sub_ps(_mm_movelh_ps(lab, lcd), vX);
        const __m128 y = _mm_sub_ps(_mm_movehl_ps(lcd, lab), vY);
        const __m128 z = _mm_sub_ps(_mm_movelh_ps(hab, hcd), vZ);
        const __m128 vSquared = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, x), _mm_mul_ps(y, y)), _mm_mul_ps(z, z));
        vCount = _mm_sub_epi32(vCount, _mm_castps_si128(_mm_cmplt_ps(vSquared, vR)));
    }
    const __m128 vc = _mm_castsi128_ps(vCount);
    int nCount = _mm_cvtsi128_si32(vCount) + _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(vc, vc, 0x55))) + _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(vc, vc, 0xAA))) + _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(vc, vc, 0xFF)));
    for (; p < pEnd; ++p)
    {
        __m128 v = _mm_sub_ps(_mm_and_ps(*p, g_00000001416CEA80), *(const __m128*)pCentre);
        v = _mm_mul_ps(v, v);
        const __m128 vSum = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
        nCount -= _mm_cvtsi128_si32(_mm_castps_si128(_mm_cmplt_ss(vSum, vR)));
    }
    pCounter->nInside += nCount;
}
