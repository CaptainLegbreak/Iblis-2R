#include <emmintrin.h>

extern const __m128 g_00000001416CEAD0;   // 0x00000001416CEAD0, 1.0f in each lane
extern const int g_00000001416D0630[];   // 0x00000001416D0630, Perlin's permutation table (doubled)

struct ValueNoise_140FB84E0
{
    char pad00[8];
    const float* pValues;                   // 0x08
};

inline float Lerp_140FB84E0(float a, float b, float t)
{
    return (b - a) * t + a;
}

// Value noise at a point: hashes the lattice corners around it through Perlin's permutation table and blends the
// eight corner values trilinearly (x, then y, then z).
// 0x0000000140FB84E0
__m128* sub_0000000140FB84E0(const ValueNoise_140FB84E0* pNoise, __m128* pResult, const __m128* pPoint)
{
    const float* V = pNoise->pValues;
    const int* P = g_00000001416D0630;

    __m128 vPoint = _mm_loadu_ps((const float*)pPoint);
    __m128i vTrunc = _mm_cvttps_epi32(vPoint);
    __m128 vTruncF = _mm_cvtepi32_ps(vTrunc);
    __m128 vBelow = _mm_cmplt_ps(vPoint, vTruncF);
    __m128 vFrac = _mm_sub_ps(vPoint, vTruncF);
    __m128i vFloor = _mm_add_epi32(_mm_castps_si128(vBelow), vTrunc);
    vFrac = _mm_add_ps(vFrac, _mm_and_ps(vBelow, g_00000001416CEAD0));

    unsigned int y = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vFloor, 4));
    unsigned int z = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(vFloor, 8));
    unsigned int x = (unsigned char)_mm_cvtsi128_si64(vFloor);
    float fx = _mm_cvtss_f32(vFrac);
    float fy = _mm_cvtss_f32(_mm_shuffle_ps(vFrac, vFrac, 0x55));
    float fz = _mm_cvtss_f32(_mm_shuffle_ps(vFrac, vFrac, 0xAA));

    unsigned int A = P[x] + y;
    unsigned int AA = P[A] + z;
    unsigned int AB = P[A + 1] + z;
    unsigned int B = P[x + 1] + y;
    unsigned int BA = P[B] + z;
    unsigned int BB = P[B + 1] + z;

    float f00 = Lerp_140FB84E0(V[AA], V[BA], fx);
    float f10 = Lerp_140FB84E0(V[AB], V[BB], fx);
    float f01 = Lerp_140FB84E0(V[AA + 1], V[BA + 1], fx);
    float f11 = Lerp_140FB84E0(V[AB + 1], V[BB + 1], fx);
    float fNear = Lerp_140FB84E0(f00, f10, fy);
    float fFar = Lerp_140FB84E0(f01, f11, fy);
    *pResult = _mm_set_ss(Lerp_140FB84E0(fNear, fFar, fz));
    return pResult;
}
