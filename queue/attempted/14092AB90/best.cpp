struct Range_14092AB90 { float fA; float fB; float fC; float fD; };
struct Settings_14092AB90 { float fA; float fB; float fC; float fD; float fE; float fF; Range_14092AB90 tRange; };
void sub_0000000140F14BA0(Settings_14092AB90* pSettings);   // 0x0000000140F14BA0
// 0x000000014092AB90
Settings_14092AB90* sub_000000014092AB90(Settings_14092AB90* pSettings, const Range_14092AB90* pRange)
{
    pSettings->fA = 0.0f;
    pSettings->fB = 2.0f;
    pSettings->fC = 5.0f;
    pSettings->fD = 200.0f;
    pSettings->fE = 0.7f;
    pSettings->fF = 0.4f;
    pSettings->tRange = *pRange;
    sub_0000000140F14BA0(pSettings);
    return pSettings;
}
