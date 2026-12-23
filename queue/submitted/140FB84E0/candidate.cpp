// Value noise at a point: hashes the lattice corners around it through Perlin's permutation table and blends the
// eight corner values.
#include <emmintrin.h>

extern const __m128 g_00000001416CEAD0;   // 0x00000001416CEAD0
extern const unsigned int g_00000001416D0630[];   // 0x00000001416D0630

// The fraction of each lane and the lattice cell below it (floor as whole numbers)
struct FloorResult_140FB84E0
{
    __m128 vFraction;
    __m128i vCell;

    FloorResult_140FB84E0() {}
};

__forceinline FloorResult_140FB84E0 Split_140FB84E0(const __m128& v)
{
    const __m128i vWhole = _mm_cvttps_epi32(v);
    const __m128 vFloor = _mm_cvtepi32_ps(vWhole);
    const __m128 vBelow = _mm_cmplt_ps(v, vFloor);

    FloorResult_140FB84E0 tResult;
    tResult.vCell = _mm_add_epi32(_mm_castps_si128(vBelow), vWhole);
    tResult.vFraction = _mm_add_ps(_mm_sub_ps(v, vFloor), _mm_and_ps(vBelow, g_00000001416CEAD0));
    return tResult;
}

struct Vector4_140FB84E0
{
    __m128 v;

    Vector4_140FB84E0() {}
    Vector4_140FB84E0(const __m128& a) : v(a) {}
};

inline float Lerp_140FB84E0(float a, float b, float t)
{
    return (b - a) * t + a;
}

struct ValueNoise_140FB84E0
{
    char pad00[8];
    const float* pValues;                   // 0x08

    Vector4_140FB84E0 sub_0000000140FB84E0(const __m128& vPoint) const;
};

// 0x0000000140FB84E0
Vector4_140FB84E0 ValueNoise_140FB84E0::sub_0000000140FB84E0(const __m128& vPoint) const
{
    const float* V = pValues;
    const unsigned int* P = g_00000001416D0630;               // Perlin's permutation table, twice

    const FloorResult_140FB84E0 t = Split_140FB84E0(_mm_loadu_ps((const float*)&vPoint));

    unsigned int y = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(t.vCell, 4));
    float fx = _mm_cvtss_f32(t.vFraction);
    unsigned int z = (unsigned char)_mm_cvtsi128_si32(_mm_srli_si128(t.vCell, 8));
    unsigned long long x = (unsigned char)_mm_cvtsi128_si64(t.vCell);
    float fy = _mm_cvtss_f32(_mm_shuffle_ps(t.vFraction, t.vFraction, 0x55));
    float fz = _mm_cvtss_f32(_mm_shuffle_ps(t.vFraction, t.vFraction, 0xAA));

    unsigned int A = P[x] + y;
    unsigned int AA = P[A] + z;
    unsigned int AB = P[A + 1] + z;
    unsigned int B = P[x + 1] + y;
    unsigned int BA = P[B] + z;
    unsigned int BB = P[B + 1] + z;

    // along x, then y, then z
    return Vector4_140FB84E0(_mm_set_ss(Lerp_140FB84E0(
        Lerp_140FB84E0(Lerp_140FB84E0(V[AA], V[BA], fx), Lerp_140FB84E0(V[AB], V[BB], fx), fy),
        Lerp_140FB84E0(Lerp_140FB84E0(V[AA + 1], V[BA + 1], fx), Lerp_140FB84E0(V[AB + 1], V[BB + 1], fx), fy), fz)));
}
