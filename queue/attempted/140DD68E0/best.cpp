struct Settings_140DD68E0
{
    char _unk0x00[0x14];
    float fScale;                                    // +0x14
};

struct Panel_140DD68E0
{
    char _unk0x000[0x668];
    float fScale;                                    // +0x668
    char _unk0x66C[0x68C - 0x66C];
    int nCount;                                      // +0x68C
    char _unk0x690[0x7E8 - 0x690];
    Settings_140DD68E0* pSettings;                   // +0x7E8
    char _unk0x7F0[0x878 - 0x7F0];
    int nBase;                                       // +0x878
};

void sub_0000000140DD6AB0(Panel_140DD68E0* pPanel);   // 0x0000000140DD6AB0

// Clamps the requested scale to 0..0.3, applies it to the panel's settings and recomputes the count.
// 0x0000000140DD68E0
bool sub_0000000140DD68E0(Panel_140DD68E0* pPanel, Settings_140DD68E0* pRequest)
{
    if (pRequest->fScale < 0.0f)
        pRequest->fScale = 0.0f;
    else if (pRequest->fScale > 0.3f)
        pRequest->fScale = 0.3f;
    pPanel->pSettings->fScale = pRequest->fScale;
    pPanel->fScale = pPanel->pSettings->fScale;
    int nCount = (int)((float)pPanel->nBase * pPanel->pSettings->fScale);
    pPanel->nCount = nCount ? nCount : 1;
    sub_0000000140DD6AB0(pPanel);
    return false;
}
