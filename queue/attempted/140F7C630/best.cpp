// 0x0000000140F7C630  the gradient of the noise at a point by forward differences: samples the summed octaves at the point
// and one step along x, y and z in a single four-wide call per octave.
#include <emmintrin.h>

extern const __m128 g_00000001415E6AF0;   // 0x00000001415E6AF0
extern const unsigned int g_00000001415E86E0[];   // 0x00000001415E86E0

struct Vector4_140F34C50
{
    float aValues[4];
};

struct Vector_140F7C630
{
    __m128 v;

    Vector_140F7C630();   // 0x00000001402DCFB0
    Vector_140F7C630(__m128 v_) : v(v_) {}
};
inline Vector_140F7C630 operator+(const Vector_140F7C630& a, const Vector_140F7C630& b) { return Vector_140F7C630(_mm_add_ps(a.v, b.v)); }
inline Vector_140F7C630 operator-(const Vector_140F7C630& a, const Vector_140F7C630& b) { return Vector_140F7C630(_mm_sub_ps(a.v, b.v)); }
inline Vector_140F7C630 operator*(const Vector_140F7C630& a, float f) { return Vector_140F7C630(_mm_mul_ps(a.v, _mm_set1_ps(f))); }

__m128* sub_0000000140F34C50(__m128* pResult, const void* pTable, const float* pValues, const __m128* pPoints);   // 0x0000000140F34C50

struct Octave_140F7C630
{
    float fFrequency;   // 0x00
    float fAmplitude;   // 0x04
};

struct Noise_140F7C630
{
    char aPad00[8];
    const float* pValues;   // 0x08
    char aPad10[0x20];   // 0x10
    float fStep;   // 0x30
    float fScale;   // 0x34
    unsigned int nOctaves;   // 0x38
    char aOctaves[1];   // 0x3C, octaves from the first aligned address

    const Octave_140F7C630* Octaves() const
    {
        return (const Octave_140F7C630*)(((unsigned long long)aOctaves + 3) & ~3ull);
    }
};

// 0x0000000140F7C630
Vector4_140F34C50* sub_0000000140F7C630(const Noise_140F7C630* pNoise, Vector4_140F34C50* pResult, const Vector4_140F34C50* pPoint)
{
    Vector_140F7C630 vMask(_mm_and_ps(_mm_set1_ps(pNoise->fStep * 2.0f), g_00000001415E6AF0));
    Vector_140F7C630 vStepZ(_mm_shuffle_ps(vMask.v, vMask.v, 0x39));
    Vector_140F7C630 vStepY(_mm_shuffle_ps(vMask.v, vMask.v, 0x4e));
    Vector_140F7C630 vStepX(_mm_shuffle_ps(vMask.v, vMask.v, 0x93));
    Vector_140F7C630 aPoints[4];
    Vector_140F7C630 vPoint(_mm_loadu_ps(pPoint->aValues));
    aPoints[2] = vPoint + vStepY;
    aPoints[3] = vPoint + vStepZ;
    aPoints[0] = vPoint;
    aPoints[1] = vPoint + vStepX;
    unsigned int nCount = pNoise->nOctaves;
    Vector_140F7C630 vSum(_mm_setzero_ps());
    Vector_140F7C630 vOffset(_mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f));
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_140F7C630& tOctave = pNoise->Octaves()[i];
        Vector_140F7C630 aAt[4];
        aAt[0] = aPoints[0] * tOctave.fFrequency + vOffset;
        aAt[1] = aPoints[1] * tOctave.fFrequency + vOffset;
        aAt[2] = aPoints[2] * tOctave.fFrequency + vOffset;
        aAt[3] = aPoints[3] * tOctave.fFrequency + vOffset;
        __m128 vNoise;
        sub_0000000140F34C50(&vNoise, g_00000001415E86E0, pNoise->pValues, &aAt[0].v);
        vSum = vSum + Vector_140F7C630(vNoise) * tOctave.fAmplitude;
    }
    vSum = vSum - Vector_140F7C630(_mm_shuffle_ps(vSum.v, vSum.v, 0));
    vSum = vSum * pNoise->fScale;
    _mm_storeu_ps(pResult->aValues, _mm_shuffle_ps(vSum.v, vSum.v, 0x39));
    return pResult;
}
