// 0x00000001410026E0  a three-component noise vector: each component is the sum of the octaves of the value noise at the
// point, the second and third read at a fixed offset so the components are independent.
#include <emmintrin.h>


struct Octave_1410026E0
{
    float fFrequency;   // 0x00
    float fAmplitude;   // 0x04
};

struct ValueNoise_140FB8640
{
    char aPad00[8];
    const float* pValues;   // 0x08
    char aPad10[0x28];   // 0x10
    unsigned int nOctaves;   // 0x38
    char aOctaves[1];   // 0x3C, octaves from the first aligned address

    const Octave_1410026E0* Octaves() const
    {
        return (const Octave_1410026E0*)(((unsigned long long)aOctaves + 3) & ~3ull);
    }
};

__m128* sub_0000000140FB8640(const ValueNoise_140FB8640* pNoise, __m128* pResult, const __m128* pPoint);   // 0x0000000140FB8640

inline __m128 Noise_1410026E0(const ValueNoise_140FB8640* pNoise, const __m128& vPoint)
{
    __m128 vResult;
    sub_0000000140FB8640(pNoise, &vResult, &vPoint);
    return vResult;
}
struct Vector_1410026E0
{
    float f[4];
};


__forceinline void Sum0(const ValueNoise_140FB8640* pNoise, __m128* pOut, const Vector_1410026E0* pPoint)
{
    unsigned int nCount = pNoise->nOctaves;
    __m128 vPoint = _mm_loadu_ps(pPoint->f);
    __m128 vSum = _mm_setzero_ps();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_1410026E0& tOctave = pNoise->Octaves()[i];
        __m128 vAt = _mm_mul_ps(_mm_set1_ps(tOctave.fFrequency), vPoint);
        __m128 vNoise;
        sub_0000000140FB8640(pNoise, &vNoise, &vAt);
        vSum = _mm_add_ps(vSum, _mm_set_ss(_mm_cvtss_f32(vNoise) * tOctave.fAmplitude));
    }
    *pOut = vSum;
}

__forceinline void Sum1(const ValueNoise_140FB8640* pNoise, __m128* pOut, const Vector_1410026E0* pPoint, __m128 vOffset)
{
    unsigned int nCount = pNoise->nOctaves;
    __m128 vPoint = _mm_loadu_ps(pPoint->f);
    __m128 vSum = _mm_setzero_ps();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_1410026E0& tOctave = pNoise->Octaves()[i];
        __m128 vAt = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(tOctave.fFrequency), vPoint), vOffset);
        __m128 vNoise;
        sub_0000000140FB8640(pNoise, &vNoise, &vAt);
        vSum = _mm_add_ps(vSum, _mm_set_ss(_mm_cvtss_f32(vNoise) * tOctave.fAmplitude));
    }
    *pOut = vSum;
}

// 0x00000001410026E0
Vector_1410026E0* sub_00000001410026E0(const ValueNoise_140FB8640* pNoise, Vector_1410026E0* pResult, const Vector_1410026E0* pPoint)
{
    __m128 vX, vY, vZ;
    Sum0(pNoise, &vX, pPoint);
    Sum1(pNoise, &vY, pPoint, _mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f));
    Sum1(pNoise, &vZ, pPoint, _mm_setr_ps(-233.145f, -113.408f, -185.31f, 0.0f));
    _mm_storeu_ps(pResult->f, _mm_movelh_ps(_mm_unpacklo_ps(vX, vY), _mm_unpacklo_ps(vZ, _mm_setzero_ps())));
    return pResult;
}
