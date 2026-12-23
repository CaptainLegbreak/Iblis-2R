#include <math.h>
#include <xmmintrin.h>

// Sets how many of the up to 24 weight pairs are used and resets each used pair to 1.0.
struct Weights_0000000140FAF930
{
    char aUnk0x00[0x38];
    unsigned int nCount;      // 0x38
    char aStorage[0x10C];     // 0x3C: the pairs start at the first 4-byte boundary after +0x3F
};

// 0x0000000140FAF930
static __declspec(noinline) void sub_0000000140FAF930(Weights_0000000140FAF930* pThis, unsigned int nCount)
{
    unsigned int n = nCount <= 24 ? nCount : 24;
    if (n <= 24)
        pThis->nCount = n;
    if (n)
    {
        float* pPair = (float*)(((unsigned long long)pThis + 0x3F) & ~3ull);
        for (unsigned long long i = n; i != 0; --i)
        {
            pPair[0] = 1.0f;
            pPair[1] = 1.0f;
            pPair += 2;
        }
    }
}
struct Owner_140FB8A80
{
    char pad00[0x28];

    void sub_0000000140FB8A80(float f);   // 0x0000000140FB8A80
};
struct Octave
{
    float fScale;                           // 0x00
    float fWeight;                          // 0x04

    void Set(float a, float b) { fScale = a; fWeight = b; }
};
struct Spectrum
{
    char pad00[0x38];
    unsigned int nCount;                    // 0x38
    char aStorage[0x10C];                   // 0x3C

    Octave* GetOctaves() { return reinterpret_cast<Octave*>((reinterpret_cast<unsigned long long>(this) + 0x3F) & ~3ull); }
    void SetScale(unsigned int i, float f) { GetOctaves()[i].fScale = f; }
    void SetWeight(unsigned int i, float f) { GetOctaves()[i].fWeight = f; }
    void SetCount(unsigned int n) { sub_0000000140FAF930(reinterpret_cast<Weights_0000000140FAF930*>(this), n); }
};
inline float Max(const float& a, const float& b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

struct Noise_140FAEDB0
{
    char pad000[0x144];
    float fScale;                           // 0x144
    float fWeight;                          // 0x148
    char pad14C[0x14];
    float fFrequency;                       // 0x160
    unsigned int nOctaves;                  // 0x164
    float fLacunarity;                      // 0x168
    float fGain;                            // 0x16C
    char pad170[0xC];
    float f17C;                             // 0x17C
    char pad180[0x10];
    float fGainScale;                       // 0x190

    void sub_0000000140FAEDB0(Spectrum* pSpectrum) const;
};

// Fills in the octaves of a noise: each one's period and weight; octaves that would all have the same period are one.
// 0x0000000140FAEDB0
void Noise_140FAEDB0::sub_0000000140FAEDB0(Spectrum* pSpectrum) const
{
    const unsigned int n = nOctaves;
    float fRate = fScale * fFrequency;
    const float fStep = Max(fLacunarity, powf(0.0000001f / fRate, 1.0f / (float)n));
    const float fDecay = fGainScale * fGain;
    float fAmount = fScale * fWeight;
    if (fStep == 1.0f || fDecay == 0.0f)
    {
        pSpectrum->SetCount(1);
        float fSum = 0.0f;
        for (unsigned int i = 0; i < n; ++i)
        {
            fSum += fAmount;
            fAmount *= fDecay;
        }
        pSpectrum->GetOctaves()[0].fScale = 1.0f / fRate;
        pSpectrum->GetOctaves()[0].fWeight = fSum;
    }
    else
    {
        pSpectrum->SetCount(n);
        for (unsigned int i = 0; i < n; ++i)
        {
            pSpectrum->SetScale(i, 1.0f / fRate);
            pSpectrum->SetWeight(i, fAmount);
            fRate *= fStep;
            fAmount *= fDecay;
        }
    }
    reinterpret_cast<Owner_140FB8A80*>(pSpectrum)->sub_0000000140FB8A80(f17C);
}
