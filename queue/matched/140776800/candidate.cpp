// Stores the settings block, then refills the curve table: entry i of (count + 1) is
// pow(i / count, exponent) * scale.
#include <math.h>

struct Settings_140776800
{
    char pad00[0x6C];
    float fScale;                           // 0x6C
    float fExponent;                        // 0x70
    char pad74[0xA0 - 0x74];
};

struct Curve_140776800
{
    char pad000[0xF0];
    short nSteps;                           // 0x0F0
    char pad0F2[0x188 - 0xF2];
    float* pTable;                          // 0x188
    char pad190[0x250 - 0x190];
    Settings_140776800 tSettings;           // 0x250
};

// 0x0000000140776800
void sub_0000000140776800(Curve_140776800* pThis, const Settings_140776800* pSettings)
{
    pThis->tSettings = *pSettings;
    float fStep = 0.0f;
    float fSteps = (float)pThis->nSteps;
    if (fSteps > 0.0f)
        fStep = 1.0f / fSteps;
    for (int i = 0; i < pThis->nSteps + 1; ++i)
    {
        pThis->pTable[i] = powf((float)i * fStep, pThis->tSettings.fExponent) * pThis->tSettings.fScale;
    }
}
