struct Range_1408B95C0 { float fA; float fB; float fC; float fD; };
struct Settings_1408B95C0 { float fA; float fB; float fC; float fD; float fE; float fF; Range_1408B95C0 tRange; };
void sub_0000000140E90870(Settings_1408B95C0* pSettings);   // 0x0000000140E90870
// 0x00000001408B95C0
Settings_1408B95C0* sub_00000001408B95C0(Settings_1408B95C0* pSettings, const Range_1408B95C0* pRange)
{
    pSettings->fA = 0.0f;
    pSettings->fB = 2.0f;
    pSettings->fC = 5.0f;
    pSettings->fD = 200.0f;
    pSettings->fE = 0.7f;
    pSettings->fF = 0.4f;
    pSettings->tRange = *pRange;
    sub_0000000140E90870(pSettings);
    return pSettings;
}
