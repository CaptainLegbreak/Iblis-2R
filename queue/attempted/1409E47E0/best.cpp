// Resets the settings to their defaults and seeds the random state from stack addresses and the field at 0x10.
struct Settings_1409E47E0
{
    unsigned char pad00[0x10];
    unsigned int nSalt;            // 0x10
    unsigned char pad14[0x24];
    int nEnabled;                  // 0x38
    bool bActive;                  // 0x3C
    unsigned char pad3D[3];
    int nValue40;                  // 0x40
    int nValue44;                  // 0x44
    int nValue48;                  // 0x48
    int nValue4C;                  // 0x4C
    int nValue50;                  // 0x50
    int nValue54;                  // 0x54
    long long nValue58;            // 0x58
    int nSeed;                     // 0x60
};

// 0x00000001409E47E0
int sub_00000001409E47E0(Settings_1409E47E0* pArg)
{
    Settings_1409E47E0* pSettings = pArg;
    pSettings->nValue40 = 500;
    pSettings->nValue44 = 400;
    pSettings->nValue48 = 1000;
    pSettings->nValue4C = 0x113;
    pSettings->nValue50 = 0x683;
    pSettings->nValue54 = 0x113;
    pSettings->nValue58 = 0x91D;
    pSettings->nEnabled = 1;
    pSettings->bActive = true;
    volatile int nSeed;
    unsigned int nMix = (unsigned int)(unsigned long long)&nSeed ^ pArg->nSalt ^ (unsigned int)(unsigned long long)&pArg;
    nMix = (((nMix >> 10) ^ nMix) >> 10) ^ nMix;
    nSeed = nMix;
    pSettings->nSeed = nMix;
    int nValue = nSeed;
    if (nValue < 0)
        pSettings->nSeed = -nValue;
    else if (nValue == 0)
        pSettings->nSeed = 123456789;
    return 0;
}
