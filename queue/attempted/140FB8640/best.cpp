#include <emmintrin.h>

extern const __m128 g_00000001416CEAD0;     // 0x00000001416CEAD0
extern const int g_00000001416D0630[];      // 0x00000001416D0630

struct Vector_140FB8640
{
    __m128 v;                               // 0x00
};

inline __m128 Lerp(__m128 a, __m128 b, __m128 t);
inline __m128 Load(const float& t) { return _mm_load_ss(&t); }
inline __m128 Lerp(const float& a, const float& b, __m128 t) { return Lerp(_mm_load_ss(&a), _mm_load_ss(&b), t); }
inline __m128 Lerp(__m128 a, __m128 b, __m128 t) { return _mm_add_ss(_mm_mul_ss(_mm_sub_ss(b, a), t), a); }

// Value noise: a permutation table picks one of 256 values for each lattice point.
struct Noise_140FB8640
{
    char unk0x00[8];
    const float* pValues;                   // 0x08

    Vector_140FB8640 sub_0000000140FB8640(const float* pPosition) const;
};

// Interpolates the values at the eight corners around a point, with the 3t^2 - 2t^3 curve.
// 0x0000000140FB8640
Vector_140FB8640 Noise_140FB8640::sub_0000000140FB8640(const float* pPosition) const
{
    const float* const pTable = pValues;
    const __m128 vPosition = _mm_loadu_ps(pPosition);
    const __m128i nTruncated = _mm_cvttps_epi32(vPosition);
    const __m128 vTruncated = _mm_cvtepi32_ps(nTruncated);
    const __m128 vBelow = _mm_cmplt_ps(vPosition, vTruncated);
    const __m128i nCell = _mm_add_epi32(nTruncated, _mm_castps_si128(vBelow));
    const __m128 t = _mm_add_ps(_mm_sub_ps(vPosition, vTruncated), _mm_and_ps(vBelow, g_00000001416CEAD0));
    const int nX = (unsigned char)_mm_cvtsi128_si64(nCell);
    const int nY = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(nCell, 4));
    const int nZ = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(nCell, 8));
    const __m128 vFade = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(3.0f), _mm_add_ps(t, t)), _mm_mul_ps(t, t));
    const __m128 vU = vFade;
    const __m128 vV = _mm_shuffle_ps(vFade, vFade, 0x55);
    const __m128 vW = _mm_shuffle_ps(vFade, vFade, 0xAA);
    const unsigned int nA = g_00000001416D0630[nX] + nY;
    unsigned long long nAA = g_00000001416D0630[nA] + nZ;
    const unsigned int nAB = g_00000001416D0630[nA + 1] + nZ;
    const unsigned int nB = g_00000001416D0630[nX + 1] + nY;
    const unsigned int nBA = g_00000001416D0630[nB] + nZ;
    const unsigned int nBB = g_00000001416D0630[nB + 1] + nZ;
    Vector_140FB8640 tResult;
    const __m128 z00 = Lerp(pTable[nAA], pTable[nBA], vU);
    const __m128 z10 = Lerp(pTable[nAA + 1], pTable[nBA + 1], vU);
    const __m128 z01 = Lerp(pTable[nAB], pTable[nBB], vU);
    const __m128 z11 = Lerp(pTable[nAB + 1], pTable[nBB + 1], vU);
    const __m128 b = Lerp(z10, z11, vV);
    const __m128 a = Lerp(z00, z01, vV);
    tResult.v = Lerp(a, b, vW);
    return tResult;
}
