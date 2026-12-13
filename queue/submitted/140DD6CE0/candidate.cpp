// Clamps the frequency (+0x28) to 20..20000, copies it into the current settings and applies them.
struct Settings_140DD6CE0
{
    char _unk0x00[0x28];
    float fFrequency;                       // 0x28
};

struct Filter_140DD6CE0
{
    char _unk0x000[0x7E8];
    Settings_140DD6CE0* pSettings;          // 0x7E8
};

void sub_0000000140DD62E0(Filter_140DD6CE0* pThis, Settings_140DD6CE0* pSettings);   // 0x0000000140DD62E0
void sub_0000000140DD6610(Filter_140DD6CE0* pThis, Settings_140DD6CE0* pSettings);   // 0x0000000140DD6610

// 0x0000000140DD6CE0
bool sub_0000000140DD6CE0(Filter_140DD6CE0* pThis, Settings_140DD6CE0* pParams)
{
    float fValue = pParams->fFrequency;
    float fFrequency;
    if (fValue < 20.0f)
    {
        pParams->fFrequency = 20.0f;
        fFrequency = 20.0f;
    }
    else
    {
        fFrequency = fValue;
        if (fValue > 20000.0f)
        {
            pParams->fFrequency = 20000.0f;
            fFrequency = 20000.0f;
        }
    }
    pThis->pSettings->fFrequency = fFrequency;
    sub_0000000140DD62E0(pThis, pThis->pSettings);
    sub_0000000140DD6610(pThis, pThis->pSettings);
    return false;
}
