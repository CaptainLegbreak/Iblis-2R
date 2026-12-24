// Clamps the frequency (+0x28) to 20..20000, copies it into the current settings and applies them.
struct Settings_140D52A10
{
    char _unk0x00[0x28];
    float fFrequency;                       // 0x28
};

struct Filter_140D52A10
{
    char _unk0x000[0x7E8];
    Settings_140D52A10* pSettings;          // 0x7E8
};

void sub_0000000140D52010(Filter_140D52A10* pThis, Settings_140D52A10* pSettings);   // 0x0000000140D52010
void sub_0000000140D52340(Filter_140D52A10* pThis, Settings_140D52A10* pSettings);   // 0x0000000140D52340

// 0x0000000140D52A10
bool sub_0000000140D52A10(Filter_140D52A10* pThis, Settings_140D52A10* pParams)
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
    sub_0000000140D52010(pThis, pThis->pSettings);
    sub_0000000140D52340(pThis, pThis->pSettings);
    return false;
}
