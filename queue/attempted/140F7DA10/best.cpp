// 0x0000000140F7DA10  the curl of the noise at a point by central differences: three sums of octaves at shifted points,
// each sampling two pairs of opposite points in a single four-wide call per octave.
#include <emmintrin.h>

extern const unsigned int g_00000001415E86E0[];   // 0x00000001415E86E0

struct Vector4_140F34C50
{
    float aValues[4];
};

struct Vector_140F7DA10
{
    __m128 v;

    Vector_140F7DA10();   // 0x00000001402DCFB0
    Vector_140F7DA10(__m128 v_) : v(v_) {}
    static __m128 Y(float y) { __m128 t = _mm_and_ps(_mm_set1_ps(y), _mm_castsi128_ps(_mm_setr_epi32(0, -1, 0, 0))); return t; }
};
inline Vector_140F7DA10 operator+(const Vector_140F7DA10& a, const Vector_140F7DA10& b) { return Vector_140F7DA10(_mm_add_ps(a.v, b.v)); }
inline Vector_140F7DA10 operator-(const Vector_140F7DA10& a, const Vector_140F7DA10& b) { return Vector_140F7DA10(_mm_sub_ps(a.v, b.v)); }
inline Vector_140F7DA10 operator*(const Vector_140F7DA10& a, float f) { return Vector_140F7DA10(_mm_mul_ps(a.v, _mm_set1_ps(f))); }

__m128* sub_0000000140F34C50(__m128* pResult, const void* pTable, const float* pValues, const __m128* pPoints);   // 0x0000000140F34C50

struct Octave_140F7DA10
{
    float fFrequency;   // 0x00
    float fAmplitude;   // 0x04
};

struct Noise_140F7DA10
{
    char aPad00[8];
    const float* pValues;   // 0x08
    char aPad10[0x20];   // 0x10
    float fStep;   // 0x30
    float fScale;   // 0x34
    unsigned int nOctaves;   // 0x38
    char aOctaves[1];   // 0x3C, octaves from the first aligned address

    const Octave_140F7DA10* Octaves() const
    {
        return (const Octave_140F7DA10*)(((unsigned long long)aOctaves + 3) & ~3ull);
    }
};

__forceinline Vector_140F7DA10 Sum0(const Noise_140F7DA10* pNoise, const Vector_140F7DA10* aPoints)
{
    unsigned int nCount = pNoise->nOctaves;
    Vector_140F7DA10 vSum(_mm_setzero_ps());
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_140F7DA10& tOctave = pNoise->Octaves()[i];
        Vector_140F7DA10 aAt[4];
        aAt[0] = aPoints[0] * tOctave.fFrequency;
        aAt[1] = aPoints[1] * tOctave.fFrequency;
        aAt[2] = aPoints[2] * tOctave.fFrequency;
        aAt[3] = aPoints[3] * tOctave.fFrequency;
        __m128 vNoise;
        sub_0000000140F34C50(&vNoise, g_00000001415E86E0, pNoise->pValues, &aAt[0].v);
        vSum = vSum + Vector_140F7DA10(vNoise) * tOctave.fAmplitude;
    }
    return vSum;
}

inline Vector_140F7DA10 operator*(const Vector_140F7DA10& a, const Vector_140F7DA10& b) { return Vector_140F7DA10(_mm_mul_ps(a.v, b.v)); }
__forceinline Vector_140F7DA10 Sum1(const Noise_140F7DA10* pNoise, const Vector_140F7DA10* aPoints, const Vector_140F7DA10& vOffset)
{
    unsigned int nCount = pNoise->nOctaves;
    Vector_140F7DA10 vSum(_mm_setzero_ps());
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_140F7DA10& tOctave = pNoise->Octaves()[i];
        Vector_140F7DA10 aAt[4];
        aAt[0] = aPoints[0] * tOctave.fFrequency + vOffset;
        aAt[1] = aPoints[1] * tOctave.fFrequency + vOffset;
        aAt[2] = aPoints[2] * tOctave.fFrequency + vOffset;
        aAt[3] = aPoints[3] * tOctave.fFrequency + vOffset;
        __m128 vNoise;
        sub_0000000140F34C50(&vNoise, g_00000001415E86E0, pNoise->pValues, &aAt[0].v);
        vSum = vSum + Vector_140F7DA10(vNoise) * tOctave.fAmplitude;
    }
    return vSum;
}

__forceinline Vector_140F7DA10 Sum2(const Noise_140F7DA10* pNoise, const Vector_140F7DA10* aPoints, const Vector_140F7DA10& vOffset)
{
    unsigned int nCount = pNoise->nOctaves;
    Vector_140F7DA10 vSum(_mm_setzero_ps());
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Octave_140F7DA10& tOctave = pNoise->Octaves()[i];
        Vector_140F7DA10 aAt[4];
        __m128 vF = _mm_set1_ps(tOctave.fFrequency);
        aAt[0] = Vector_140F7DA10(_mm_mul_ps(aPoints[0].v, vF)) + vOffset;
        aAt[1] = Vector_140F7DA10(_mm_mul_ps(aPoints[1].v, vF)) + vOffset;
        aAt[2] = Vector_140F7DA10(_mm_mul_ps(aPoints[2].v, vF)) + vOffset;
        aAt[3] = Vector_140F7DA10(_mm_mul_ps(aPoints[3].v, vF)) + vOffset;
        __m128 vNoise;
        sub_0000000140F34C50(&vNoise, g_00000001415E86E0, pNoise->pValues, &aAt[0].v);
        vSum = vSum + Vector_140F7DA10(vNoise) * tOctave.fAmplitude;
    }
    return vSum;
}

// 0x0000000140F7DA10
Vector4_140F34C50* sub_0000000140F7DA10(const Noise_140F7DA10* pNoise, Vector4_140F34C50* pResult, const Vector4_140F34C50* pPoint)
{
    Vector_140F7DA10 aPoints[4];
    Vector_140F7DA10 vPoint(_mm_loadu_ps(pPoint->aValues));
    Vector_140F7DA10 vStepY(Vector_140F7DA10::Y(pNoise->fStep));
    Vector_140F7DA10 vStepZ(_mm_shuffle_ps(vStepY.v, vStepY.v, 0x93));
    Vector_140F7DA10 vStepX(_mm_shuffle_ps(vStepY.v, vStepY.v, 0x39));
    aPoints[0] = vStepZ + vPoint;
    aPoints[1] = vPoint - vStepZ;
    aPoints[2] = vStepY + vPoint;
    aPoints[3] = vPoint - vStepY;
    Vector_140F7DA10 vA = Sum0(pNoise, aPoints);
    aPoints[0] = vStepX + vPoint;
    aPoints[1] = vPoint - vStepX;
    aPoints[2] = vStepZ + vPoint;
    aPoints[3] = vPoint - vStepZ;
    Vector_140F7DA10 vB = Sum1(pNoise, aPoints, Vector_140F7DA10(_mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f)));
    aPoints[0] = vStepY + vPoint;
    aPoints[1] = vPoint - vStepY;
    aPoints[2] = vStepX + vPoint;
    aPoints[3] = vPoint - vStepX;
    Vector_140F7DA10 vC = Sum2(pNoise, aPoints, Vector_140F7DA10(_mm_setr_ps(-233.145f, -113.408f, -185.31f, 0.0f)));
    __m128 vB1 = _mm_shuffle_ps(vB.v, vB.v, 0x9c);
    __m128 vA1 = _mm_shuffle_ps(vA.v, vA.v, 0x9c);
    __m128 vC1 = _mm_shuffle_ps(vC.v, vC.v, 0x9c);
    __m128 vAB = _mm_sub_ps(_mm_movelh_ps(vA1, vB1), _mm_movehl_ps(vB1, vA1));
    __m128 vCB = _mm_sub_ps(_mm_movelh_ps(vC1, vB1), _mm_movehl_ps(vB1, vC1));
    vAB = _mm_shuffle_ps(vAB, vAB, 0x93);
    __m128 vCurl = _mm_add_ps(vCB, vAB);
    _mm_storeu_ps(pResult->aValues, _mm_mul_ps(vCurl, _mm_set1_ps(pNoise->fScale)));
    return pResult;
}
