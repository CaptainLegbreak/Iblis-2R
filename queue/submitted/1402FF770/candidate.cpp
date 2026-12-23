// Iblis-Codex's DRLGTILESUB_DoSubstitutions (1.14d 0x00670170, Source/D2Common/DRLG/TileSub.cpp), D2R form.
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
    int nTrials[5];                     // +0x130
    int nMax[5];                        // +0x144

    LayerInfo_1402FF2F0* pLayerInfo;    // +0x158
};

struct D2UnkOutdoorStrc2
{
    D2DrlgRoomStrc* pDrlgRoom;          // +0x00
    char _unk0x08[0x58];
    int nSubTheme;                      // +0x60
};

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

struct D2CoordStrc
{
    int nX;
    int nY;
};

// 0x00000001402FF770
void DRLGTILESUB_DoSubstitutions(unsigned char nVersion, D2UnkOutdoorStrc2* pOutdoor, D2LvlSubTxt* pRecord)
{
    D2DrlgRoomStrc* pRoom = pOutdoor->pDrlgRoom;
    LayerInfo_1402FF2F0* pFile = pRecord->pLayerInfo;
    if (!pFile->nSubstGroups)
        return;
    const int nMax = pRecord->nMax[pOutdoor->nSubTheme];
    for (int nCount = 0; nCount < nMax; ++nCount)
    {
        const int nGroup = DRLGTILESUB_RollLimitedRandomNumberInline(&pRoom->pSeed, pFile->nSubstGroups);
        D2DrlgSubstGroupStrc* pGroup = &pFile->pSubstGroups[nGroup];
        int nWidth = pRoom->pDrlgCoord.nWidth - pGroup->tBox.nWidth + 1;
        int nHeight = pRoom->pDrlgCoord.nHeight - pGroup->tBox.nHeight + 1;
        if (nWidth > 1 && nHeight > 1)
        {
            const int nTrials = pRecord->nTrials[pOutdoor->nSubTheme];
            if (nTrials == -1)
            {
                const int nAvailableWidth = nWidth - 1;
                const int nArea = nAvailableWidth * (nHeight - 1);
                if (!nArea) continue;
                D2CoordStrc tCoords[256];
                for (int i = 0; i < nArea; ++i)
                {
                    tCoords[i].nX = i % nAvailableWidth;
                    tCoords[i].nY = i / nAvailableWidth;
                }
                for (int i = 0; i < nArea; ++i)
                {
                    const int nRand1 = DRLGTILESUB_RollLimitedRandomNumberInline(&pRoom->pSeed, nArea);
                    const int nRand2 = DRLGTILESUB_RollLimitedRandomNumberInline(&pRoom->pSeed, nArea);
                    D2CoordStrc tTemp = tCoords[nRand1];
                    tCoords[nRand1] = tCoords[nRand2];
                    tCoords[nRand2] = tTemp;
                }
                for (int i = 0; i < nArea; ++i)
                {
                    int nX = tCoords[i].nX + 1;
                    int nY = tCoords[i].nY + 1;
                    if (sub_00000001402FF130(nX, nY, pOutdoor, pGroup, pRecord))
                    {
                        sub_00000001402FEB50(nVersion, nX, nY, pOutdoor, pGroup, pRecord, 0, nGroup);
                        break;
                    }
                }
            }
            else
            {
                for (int i = 0; i < nTrials; ++i)
                {
                    int nX = DRLGTILESUB_RollLimitedRandomNumberInline(&pRoom->pSeed, nWidth - 1) + 1;
                    int nY = DRLGTILESUB_RollLimitedRandomNumberInline(&pRoom->pSeed, nHeight - 1) + 1;
                    if (sub_00000001402FF130(nX, nY, pOutdoor, pGroup, pRecord))
                    {
                        sub_00000001402FEB50(nVersion, nX, nY, pOutdoor, pGroup, pRecord, 0, nGroup);
                        break;
                    }
                }
            }
        }
    }
}
