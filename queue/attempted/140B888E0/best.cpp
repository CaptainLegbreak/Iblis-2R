// Looks up an on/off setting for a code: the code's bits 8-12 pick one of three bands (below 0x500, below 0xA00,
// the rest), bit 6 picks one of the band's two entries, and the mode picks the table (2 or 3; 1 and others are off).

struct Pair_140B888E0
{
    bool bSet;                                  // bit 6 set
    bool bClear;                                // bit 6 clear
};

struct Settings_140B888E0
{
    char unk0x000[0x228];
    Pair_140B888E0 aMode2[3];                   // 0x228
    Pair_140B888E0 aMode3[3];                   // 0x22E
};

char* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

inline Settings_140B888E0* GetSettings_140B888E0()
{
    return reinterpret_cast<Settings_140B888E0*>(sub_0000000140B8B7B0() + 0x50B5F0);
}

// 0x0000000140B888E0
bool sub_0000000140B888E0(unsigned short nCode, unsigned char nMode)
{
    if (nMode == 1)
        return false;
    unsigned short nBand = nCode & 0x1F00;
    int nIndex = 2;
    if (nBand < 0xA00)
        nIndex = nBand >= 0x500;
    if ((static_cast<unsigned char>(nCode) >> 6) & 1)
    {
        Settings_140B888E0* pSettings = GetSettings_140B888E0();
        switch (nMode)
        {
        case 2: return pSettings->aMode2[nIndex].bSet;
        case 3: return pSettings->aMode3[nIndex].bSet;
        default: return false;
        }
    }
    else
    {
        Settings_140B888E0* pSettings = GetSettings_140B888E0();
        switch (nMode)
        {
        case 2: return pSettings->aMode2[nIndex].bClear;
        case 3: return pSettings->aMode3[nIndex].bClear;
        default: return false;
        }
    }
}
