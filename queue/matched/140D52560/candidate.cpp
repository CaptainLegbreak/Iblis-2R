extern "C" double __cdecl pow(double x, double y);
extern "C" double __cdecl sqrt(double x);
#pragma intrinsic(sqrt)

struct VolumeParams_140D52560
{
    int nBaseVolume;                        // 0x00, millibels
    char pad4[0xC];
    int nVolume;                            // 0x10, millibels
};

struct Voice_140D52560
{
    char pad0[0x10];
    int nVolume;                            // 0x10
};

struct Sound_140D52560
{
    char pad0[0x48C];
    float fGain;                            // 0x48C
    char pad490[0x7E8 - 0x490];
    Voice_140D52560* pVoice;                // 0x7E8
};

// Clamps the volume to -10000..1000 millibels, hands it to the voice, and turns base plus volume into a linear gain
// scaled by the square root of 1/8.
// 0x0000000140D52560
bool sub_0000000140D52560(Sound_140D52560* pThis, VolumeParams_140D52560* pParams)
{
    if (pParams->nVolume < -10000)
        pParams->nVolume = -10000;
    else if (pParams->nVolume > 1000)
        pParams->nVolume = 1000;
    pThis->pVoice->nVolume = pParams->nVolume;
    float fGain = (float)pow(10.0, (float)(pParams->nBaseVolume + pParams->nVolume) * 0.01f / 20.0f);
    pThis->fGain = fGain * (float)sqrt(0.125);
    return false;
}
