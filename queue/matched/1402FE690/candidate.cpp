// Iblis-Codex's DRLGTILESUB_ApplySubstGroup (1.14d 0x0066F690, Source/D2Common/DRLG/TileSub.cpp), D2R form.
struct D2SeedStrc
{
    unsigned int nLowSeed;              // 0x00
    unsigned int nHighSeed;             // 0x04
};

struct D2DrlgOutdoorInfoStrc
{
    unsigned int dwFlags;               // 0x00
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x18];
    D2DrlgOutdoorInfoStrc* pOutdoors;   // 0x18
    char unk0x020[0x1E4 - 0x20];
    D2SeedStrc pSeed;                   // 0x1E4
    char unk0x1EC[0x1F8 - 0x1EC];
    int nLevelId;                       // 0x1F8
};

struct D2UnkOutdoorStrc
{
    D2DrlgLevelStrc* pLevel;            // 0x00
    int* field_8;                       // 0x08
    char unk0x10[0x18];
    int nLvlSubId;                      // 0x28
};

struct D2LvlSubTxt
{
    char unk0x00[0x44];
    unsigned int dwBordType;            // 0x44
    char unk0x48[4];
    int dwGridSize;                     // 0x4C
};

struct D2DrlgSubstGroupBoxStrc
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nWidth;                         // 0x08
    int nHeight;                        // 0x0C
};

struct D2DrlgSubstGroupStrc
{
    D2DrlgSubstGroupBoxStrc tBox;       // 0x00
    int field_10;                       // 0x10
    int nSubstGroup;                    // 0x14
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct Visitor_1402FE270;
struct Rect_1402FE270;
struct Map_1402FE270;
bool sub_00000001402FE270(unsigned char nLevel, int nX, int nY, const Visitor_1402FE270* pVisitor, const Rect_1402FE270* pRect, const Map_1402FE270* pMap);   // 0x00000001402FE270
void sub_00000001402FE450(unsigned char nVersion, int nX, int nY, D2UnkOutdoorStrc* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord, int nOffsetX);   // 0x00000001402FE450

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

// 0x00000001402FE690
bool DRLGTILESUB_ApplySubstGroup(unsigned char nVersion, D2UnkOutdoorStrc* pOutdoor, D2LvlSubTxt* pLvlSubTxtRecord, D2DrlgSubstGroupStrc* pSubstGroup)
{
    D2CoordStrc pCoord[256];
    int bWilderness;
    int bSmallWilderness;
    int* pBox = pOutdoor->field_8;
    D2DrlgLevelStrc* pLevel = pOutdoor->pLevel;
    const int bSubType1 = pOutdoor->nLvlSubId == 1;
    const int nFlags = pLevel->pOutdoors->dwFlags & 12;

    if (pLevel->nLevelId >= 2 && pLevel->nLevelId <= 7)
        bWilderness = 1;
    else
        bWilderness = 0;

    const int nOffset = bSubType1 && nFlags ? -1 : 1;
    const int nWidth = pBox[2] - pSubstGroup->tBox.nWidth * pLvlSubTxtRecord->dwGridSize + nOffset;
    const int nHeight = pBox[3] - pSubstGroup->tBox.nHeight * pLvlSubTxtRecord->dwGridSize + 1;
    const int nArea = nWidth * nHeight;
    if (nArea)
    {
        if (bSubType1 && bWilderness && nWidth < 6 && nHeight < 6)
            bSmallWilderness = 1;
        else
            bSmallWilderness = 0;

        for (int i = 0; i < nArea; ++i)
        {
            pCoord[i].nX = i % nWidth;
            pCoord[i].nY = i / nWidth;
        }

        for (int i = 0; i < nArea; ++i)
        {
            const int nRand1 = DRLGTILESUB_RollLimitedRandomNumberInline(&pLevel->pSeed, nArea);
            const int nRand2 = DRLGTILESUB_RollLimitedRandomNumberInline(&pLevel->pSeed, nArea);
            const D2CoordStrc tTemp = pCoord[nRand1];
            pCoord[nRand1] = pCoord[nRand2];
            pCoord[nRand2] = tTemp;
        }

        for (int i = 0; i < nArea; ++i)
        {
            const int nX = pCoord[i].nX;
            const int nY = pCoord[i].nY;
            if (!bSmallWilderness || nX != 2 || nY != 2)
            {
                if (sub_00000001402FE270(nVersion, nX, nY, (const Visitor_1402FE270*)pOutdoor, (const Rect_1402FE270*)pSubstGroup, (const Map_1402FE270*)pLvlSubTxtRecord))
                {
                    sub_00000001402FE450(nVersion, nX, nY, pOutdoor, pSubstGroup, pLvlSubTxtRecord, (DRLGTILESUB_RollLimitedRandomNumberInline(&pLevel->pSeed, pSubstGroup->nSubstGroup) + 1) * (pSubstGroup->tBox.nWidth + 1));
                    if (pLvlSubTxtRecord->dwBordType <= 1)
                        return 1;
                }
            }
        }
    }
    return 0;
}
