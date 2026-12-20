#include <math.h>

struct Voice_140DD6970
{
    char pad00[0x18];
    int nVolume;
};

struct Params_140DD6970
{
    int nBase;
    char pad04[0x14];
    int nVolume;
};

struct Object_140DD6970
{
    char pad000[0x3F8];
    float aWeights[0x26];
    float fGain;
    char pad494[0x4CC - 0x494];
    int nWeights;
    char pad4D0[0x7E8 - 0x4D0];
    Voice_140DD6970* pVoice;
};

// Clamps the volume (in hundredths of a decibel), passes it on, and sets the normalised output gain.
// 0x0000000140DD6970
bool sub_0000000140DD6970(Object_140DD6970* pObject, Params_140DD6970* pParams)
{
    if (pParams->nVolume < -10000)
        pParams->nVolume = -10000;
    else if (pParams->nVolume > 2000)
        pParams->nVolume = 2000;
    pObject->pVoice->nVolume = pParams->nVolume;
    float fGain = static_cast<float>(pow(10.0, static_cast<float>(pParams->nBase + pParams->nVolume) * 0.01f / 20.0f));
    int nWeights = pObject->nWeights;
    float fSum = 0.0f;
    if (nWeights > 0)
    {
        const float* pWeight = pObject->aWeights;
        unsigned long long nLeft = static_cast<unsigned int>(nWeights);
        do
        {
            fSum += *pWeight * *pWeight;
            ++pWeight;
        } while (--nLeft);
    }
    float fMean = fSum / static_cast<float>(nWeights);
    float fFactor = 1.0f;
    if (fMean != 1.0f)
        fFactor = fMean / (1.0f - fMean) + 1.0f;
    if (fFactor > 0.0f)
        fGain /= static_cast<float>(sqrt(static_cast<double>(fFactor)));
    pObject->fGain = static_cast<float>(sqrt(0.125)) * fGain;
    return false;
}
