// Computes the flickering light colour of a sky effect and returns it normalised, with its length.
#include <cmath>
#include <xmmintrin.h>

struct Vec3_140875340
{
    float x;
    float y;
    float z;

    Vec3_140875340 operator*(float fScale) const
    {
        Vec3_140875340 t = {x * fScale, y * fScale, z * fScale};
        return t;
    }
    Vec3_140875340 operator+(const Vec3_140875340& tOther) const
    {
        Vec3_140875340 t = {x + tOther.x, y + tOther.y, z + tOther.z};
        return t;
    }
};

struct Vec4_140875340
{
    float x;
    float y;
    float z;
    float w;
};

struct Wave_1408756A0
{
    const float* phase;
    const float* amplitude;
};

struct Sky_140875340
{
    float fAngle;      // 0x00
    float fCloudiness; // 0x04
    float fPhase;      // 0x08
};

float sub_00000001408756A0(Wave_1408756A0* self, float time); // 0x00000001408756A0

extern unsigned long long g_0000000141E0B608; // 0x0000000141E0B608
extern const __m128 g_000000014162B080;       // 0x000000014162B080
extern float g_00000001418A8538;              // 0x00000001418A8538
extern float g_00000001418A853C;              // 0x00000001418A853C
extern float g_00000001418A8540;              // 0x00000001418A8540
extern float g_00000001418A8544;              // 0x00000001418A8544

static inline const float& Clamp(const float& fValue, const float& fLow, const float& fHigh)
{
    return fValue < fLow ? fLow : fHigh < fValue ? fHigh
                                                 : fValue;
}

static inline float Flicker(float fArc, float fBrightness)
{
    return fBrightness * (cosf(fArc * 3.0f) * cosf(fArc) * cosf(fArc * 5.0f) * cosf(fArc * 7.0f) + sinf(fArc * 25.0f) * 0.1f);
}

// 0x0000000140875340
void sub_0000000140875340(Sky_140875340* pSky, Vec3_140875340* pColor, float* pLength)
{ float* k_pLength = pLength;
    const float fTime = (float)(long long)g_0000000141E0B608 / 1000000000.0f;
    float& fCycle = *(float*)&pLength; fCycle = cosf(pSky->fPhase) + cosf(pSky->fAngle);
    const __m128 vSpeed = g_000000014162B080;
    const float fFlash = g_00000001418A8544;

    float fArc = _mm_cvtss_f32(vSpeed) * 0.25f * fTime + fCycle * 6.2831855f;
    const float fGlow = Flicker(fArc, _mm_cvtss_f32(_mm_shuffle_ps(vSpeed, vSpeed, 0x55)) * (fFlash * 4.2f));

    float fAmplitude = _mm_cvtss_f32(_mm_shuffle_ps(vSpeed, vSpeed, 0xFF)) * (fFlash * 0.35f);
    float fPhase = _mm_cvtss_f32(_mm_shuffle_ps(vSpeed, vSpeed, 0xAA)) * fTime;
    Wave_1408756A0 tWave = {&fPhase, &fAmplitude};
    Vec3_140875340 tFlash = {fGlow * g_00000001418A8538, fGlow * g_00000001418A853C, fGlow * g_00000001418A8540};
    Vec3_140875340 tBands = {sub_00000001408756A0(&tWave, fCycle + 0.3f), sub_00000001408756A0(&tWave, fCycle + 0.6f), sub_00000001408756A0(&tWave, fCycle + 0.9f)};

    const Vec3_140875340 tZero = {0.0f, 0.0f, 0.0f};
    Vec3_140875340 tColor = tZero + tFlash * 0.8f + tBands * 0.6f;
    tColor = tColor * Clamp(pSky->fCloudiness / 30.0f, 0.1f, 1.0f);

    const float fLengthSquared = tColor.x * tColor.x + tColor.y * tColor.y + tColor.z * tColor.z;
    const float fLength = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fLengthSquared)));
    *k_pLength = fLength;

    Vec3_140875340 tUnscaled;
    const Vec3_140875340* pResult;
    if (fLengthSquared > 1.17549435e-35f)
    {
        tColor = tColor * (1.0f / fLength);
        pResult = &tColor;
    }
    else
    {
        tUnscaled = tColor;
        pResult = &tUnscaled;
    }
    *pColor = *pResult;
}
