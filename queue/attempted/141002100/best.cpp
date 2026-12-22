// 0x0000000141002100  a three-component noise vector: each component is the sum of the octaves of the value noise at the
// point, the second and third read at a fixed offset so the components are independent.
#include <emmintrin.h>


struct Octave_141002100
{
    float fFrequency;   // 0x00
    float fAmplitude;   // 0x04
};

struct ValueNoise_140FB84E0
{
    char aPad00[8];
    const float* pValues;   // 0x08
    char aPad10[0x28];   // 0x10
    unsigned int nOctaves;   // 0x38
    char aOctaves[1];   // 0x3C, octaves from the first aligned address

    const Octave_141002100* Octaves() const
    {
        return (const Octave_141002100*)(((unsigned long long)aOctaves + 3) & ~3ull);
    }
};

__m128* sub_0000000140FB84E0(const ValueNoise_140FB84E0* pNoise, __m128* pResult, const __m128* pPoint);   // 0x0000000140FB84E0

inline __m128 Noise_141002100(const ValueNoise_140FB84E0* pNoise, const __m128& vPoint)
{
    __m128 vResult;
    sub_0000000140FB84E0(pNoise, &vResult, &vPoint);
    return vResult;
}
struct Vector_141002100
{
    float f[4];
};


__forceinline void Sum0(const ValueNoise_140FB84E0* pNoise, __m128* pOut, const Vector_141002100* pPoint)
{
    unsigned int nCount = pNoise->nOctaves;
    __m128 vPoint = _mm_loadu_ps(pPoint->f);
    __m128 vSum = _mm_setzero_ps();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_141002100& tOctave = pNoise->Octaves()[i];
        __m128 vAt = _mm_mul_ps(_mm_set1_ps(tOctave.fFrequency), vPoint);
        __m128 vNoise;
        sub_0000000140FB84E0(pNoise, &vNoise, &vAt);
        vSum = _mm_add_ps(vSum, _mm_set_ss(_mm_cvtss_f32(vNoise) * tOctave.fAmplitude));
    }
    *pOut = vSum;
}

__forceinline void Sum1(const ValueNoise_140FB84E0* pNoise, __m128* pOut, const Vector_141002100* pPoint, __m128 vOffset)
{
    unsigned int nCount = pNoise->nOctaves;
    __m128 vPoint = _mm_loadu_ps(pPoint->f);
    __m128 vSum = _mm_setzero_ps();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_141002100& tOctave = pNoise->Octaves()[i];
        __m128 vAt = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(tOctave.fFrequency), vPoint), vOffset);
        __m128 vNoise;
        sub_0000000140FB84E0(pNoise, &vNoise, &vAt);
        vSum = _mm_add_ps(vSum, _mm_set_ss(_mm_cvtss_f32(vNoise) * tOctave.fAmplitude));
    }
    *pOut = vSum;
}

// 0x0000000141002100
Vector_141002100* sub_0000000141002100(const ValueNoise_140FB84E0* pNoise, Vector_141002100* pResult, const Vector_141002100* pPoint)
{
    __m128 vX, vY, vZ;
    Sum0(pNoise, &vX, pPoint);
    Sum1(pNoise, &vY, pPoint, _mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f));
    Sum1(pNoise, &vZ, pPoint, _mm_setr_ps(-233.145f, -113.408f, -185.31f, 0.0f));
    _mm_storeu_ps(pResult->f, _mm_movelh_ps(_mm_unpacklo_ps(vX, vY), _mm_unpacklo_ps(vZ, _mm_setzero_ps())));
    return pResult;
}
