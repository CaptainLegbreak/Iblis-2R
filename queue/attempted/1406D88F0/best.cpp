struct D2PaletteTableStrc
{
    unsigned char* pTransPalettes[3];               // 0x00
    unsigned char* pShadowLightGammaPalettes[49];   // 0x18
    unsigned char* pStandardShiftPalettes[13];      // 0x1A0
    unsigned char* pScreenPalette;                  // 0x208
    unsigned char* pLuminancePalette;               // 0x210
    unsigned char* pDarkBlendPalette;               // 0x218
    unsigned char* pDarkenPalette;                  // 0x220
    unsigned char* pStandardColorsPalette;          // 0x228
    unsigned char* pRemap;                          // 0x230
    unsigned char* pRedPaletteMap;                  // 0x238
};

extern D2PaletteTableStrc* gpPaletteTables;                 // 0x0000000141D709D0

// Returns the index of the standard color (13 three-byte entries) closest to the given color.
// 0x00000001406D88F0
int sub_00000001406D88F0(int nC0, int nC1, int nC2)
{
    int nBest = 0;
    int nBestDistance = 0x7FFFFFFF;
    const unsigned char* pColor = gpPaletteTables->pStandardColorsPalette;
    for (int i = 0; i < 13; ++i)
    {
        [&](const unsigned char* pEntry)
        {
            const int nDelta0 = pEntry[0] - nC0;
            const int nDelta1 = pEntry[1] - nC1;
            const int nDelta2 = pEntry[2] - nC2;
            const int nDistance = nDelta1 * nDelta1 + nDelta2 * nDelta2 + nDelta0 * nDelta0;
            nBest = nDistance < nBestDistance ? i : nBest;
            nBestDistance = nDistance < nBestDistance ? nDistance : nBestDistance;
        }(pColor);
        pColor += 3;
    }
    return nBest;
}
