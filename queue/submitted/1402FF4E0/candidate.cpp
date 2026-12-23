// Iblis-Codex's DRLGTILESUB_SubstituteAll (1.14d 0x0066FF50, Source/D2Common/DRLG/TileSub.cpp), D2R form.
struct D2SeedStrc
{
    unsigned int nLowSeed;              // 0x00
    unsigned int nHighSeed;             // 0x04
};

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x30];
    D2SeedStrc pSeed;                   // 0x30
    char unk0x38[0x60 - 0x38];
    D2DrlgCoordStrc pDrlgCoord;         // 0x60
};

struct D2DrlgSubstGroupStrc
{
    D2DrlgCoordStrc tBox;               // +0x00
    int field_10;                       // +0x10
    int nSubstGroup;                    // +0x14
};

struct LayerInfo_1402FF2F0
{
    int nSubstMethod;                   // +0x00
    char _unk0x04[0x18];
    int bWallLayer;                     // +0x1C
    int bFloorLayer;                    // +0x20
    char _unk0x24[0x88 - 0x24];
    int nSubstGroups;                   // +0x88
    char _unk0x8C[4];
    D2DrlgSubstGroupStrc* pSubstGroups; // +0x90
};

struct D2LvlSubTxt
{
    char _unk0x00[0x11C];
    int nProb[5];                       // +0x11C
    char _unk0x130[0x158 - 0x130];
    LayerInfo_1402FF2F0* pLayerInfo;    // +0x158
};

struct D2UnkOutdoorStrc2
{
    D2DrlgRoomStrc* pDrlgRoom;          // +0x00
    char _unk0x08[0x58];
    int nSubTheme;                      // +0x60
};

bool DRLGTILESUB_TestSubstGroupTiles(int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord);   // 0x00000001402FF2F0
bool sub_00000001402FF130(int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord);   // 0x00000001402FF130
void sub_00000001402FEB50(unsigned char nVersion, int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord, int nOffset, int nGroup);   // 0x00000001402FEB50

inline unsigned int DRLGTILESUB_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int DRLGTILESUB_RollLimitedRandomNumberInline(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return DRLGTILESUB_RollRandomNumberInline(pSeed) % nMax;
    return DRLGTILESUB_RollRandomNumberInline(pSeed) & (nMax - 1);
}

// 0x00000001402FF4E0
void DRLGTILESUB_SubstituteAll(unsigned char nVersion, D2UnkOutdoorStrc2* pOutdoor, D2LvlSubTxt* pLvlSubTxtRecord)
{
    D2DrlgRoomStrc* pDrlgRoom = pOutdoor->pDrlgRoom;
    LayerInfo_1402FF2F0* pDrlgFile = pLvlSubTxtRecord->pLayerInfo;

    for (int nGroup = 0; nGroup < pDrlgFile->nSubstGroups; ++nGroup)
    {
        D2DrlgSubstGroupStrc* pSubstGroup = &pDrlgFile->pSubstGroups[nGroup];
        const int nWidth = pDrlgRoom->pDrlgCoord.nWidth - pSubstGroup->tBox.nWidth + 1;
        const int nHeight = pDrlgRoom->pDrlgCoord.nHeight - pSubstGroup->tBox.nHeight + 1;
        if (nWidth > 0 && nHeight > 0)
        {
            switch (pDrlgFile->nSubstMethod)
            {
            case 1:
                for (int nY = 1; nY < nHeight; ++nY)
                {
                    for (int nX = 1; nX < nWidth; ++nX)
                    {
                        if (sub_00000001402FF130(nX, nY, pOutdoor, pSubstGroup, pLvlSubTxtRecord))
                        {
                            sub_00000001402FEB50(nVersion, nX, nY, pOutdoor, pSubstGroup, pLvlSubTxtRecord, 0, nGroup);
                        }
                    }
                }
                break;

            case 2:
                for (int nY = 0; nY < nHeight; ++nY)
                {
                    for (int nX = 0; nX < nWidth; ++nX)
                    {
                        if (DRLGTILESUB_TestSubstGroupTiles(nX, nY, pOutdoor, pSubstGroup, pLvlSubTxtRecord))
                        {
                            const int nRoll = DRLGTILESUB_RollLimitedRandomNumberInline(&pDrlgRoom->pSeed, 100);
                            if (pLvlSubTxtRecord->nProb[pOutdoor->nSubTheme] < nRoll)
                            {
                                const int nPick = DRLGTILESUB_RollLimitedRandomNumberInline(&pDrlgRoom->pSeed, pSubstGroup->nSubstGroup);
                                sub_00000001402FEB50(nVersion, nX, nY, pOutdoor, pSubstGroup, pLvlSubTxtRecord, (pSubstGroup->tBox.nWidth + 1) * (nPick + 1), nGroup);
                            }
                        }
                    }
                }
                break;
            }
        }
    }
}
