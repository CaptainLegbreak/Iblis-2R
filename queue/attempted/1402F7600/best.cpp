// iblis: std:c++17
// Iblis-Codex's DRLGOUTPLACE_InitLevelLinks (1.14d, Source/D2Common/DRLG/OutPlace.cpp), D2R form: the linkers take the
// version, and the level and warp lookups are inlined.
#include "D2Assert.h"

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

struct D2DrlgPresetInfoStrc
{
    void* pDrlgMap;                     // 0x00
    int nDirection;                     // 0x08
};

struct D2DrlgStrc;

struct D2DrlgLevelStrc
{
    int nDrlgType;                      // 0x00
    char unk0x04[0x14];
    D2DrlgPresetInfoStrc* pPreset;      // 0x18
    char unk0x20[4];
    D2DrlgCoordStrc pLevelCoords;       // 0x24
    char unk0x34[0x184];
    D2DrlgLevelStrc* pNextLevel;        // 0x1B8
    char unk0x1C0[0x38];
    int nLevelId;                       // 0x1F8
};

struct D2DrlgStrc
{
    D2SeedStrc pSeed;                   // 0x000
    char unk0x008[0x830 - 0x8];
    unsigned char nDifficulty;          // 0x830
    char unk0x831[0x37];
    D2DrlgLevelStrc* pLevel;            // 0x868
    unsigned char nAct;                 // 0x870
};

struct D2LevelDefBin
{
    char unk0x00[0x0C];
    int dwSizeX[3];                     // 0x0C
    int dwSizeY[3];                     // 0x18
    int dwOffsetX;                      // 0x24
    int dwOffsetY;                      // 0x28
    char unk0x2C[0x9C - 0x2C];
};

struct D2DataTables
{
    char unk0x0000[0x1488];
    int nLevelsCount;                   // 0x1488
    char unk0x148C[0x14C0 - 0x148C];
    D2LevelDefBin* pLevelDefs;          // 0x14C0
};

struct D2DataTablesSlotStrc
{
    D2DataTables* tables;
    void* other;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2DrlgLevelLinkDataStrc;
typedef int (*DRLGLINKFN)(unsigned char nVersion, D2DrlgLevelLinkDataStrc* pLevelLinkData);

struct D2DrlgLinkStrc
{
    void* pfLinker;                     // 0x00
    int nLevel;                         // 0x08
    int nLevelLink;                     // 0x0C
    int nLevelLinkEx;                   // 0x10
};

struct D2DrlgLevelLinkDataStrc
{
    D2SeedStrc pSeed;                   // 0x00
    D2DrlgCoordStrc pLevelCoord[15];    // 0x08
    const D2DrlgLinkStrc* pLink;        // 0xF8
    int nRand[4][15];                   // 0x100
    int nIteration;                     // 0x1F0
    int nCurrentLevel;                  // 0x1F4
};

struct Unit_1402F7490;
typedef int (*LINKFN)(const void* storage, int count);
typedef void (*FLAGFN)(Unit_1402F7490* pUnit, int nIndex, const int* aValues);

struct Node_140259460
{
    int id;
    int a[8];
    int b[8];
    int unused;
    Node_140259460* next;
};

struct Owner;

D2DrlgLevelStrc* sub_0000000140258560(unsigned char, D2DrlgStrc*, int); // 0x0000000140258560
// iblis: differs other units give it placeholder types (Item*, Owner*); it allocates the level that DRLG_GetLevel returns, as 0x1402EBAC0 and 0x140304F10 declare it
Node_140259460* sub_0000000140259460(unsigned char version, Owner* owner, int id); // 0x0000000140259460

inline D2DrlgLevelStrc* DRLG_GetLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgLevelStrc* pLevel = pDrlg->pLevel; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            return pLevel;
        }
    }
    return sub_0000000140258560(nVersion, pDrlg, nLevelId);
}

inline D2LevelDefBin* DATATBLS_GetLevelDefRecord(unsigned char nVersion, int nLevelId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTables* const& pTables = g_aDataTables[nVersion].tables;
    if (nLevelId >= 0 && nLevelId < pTables->nLevelsCount)
    {
        return &pTables->pLevelDefs[nLevelId];
    }
    return nullptr;
}

inline Node_140259460* DRLG_SetWarpId(Node_140259460* pDrlgWarp, int nVis, int nWarp, int nId)
{
    for (int i = 0; i < 8; ++i)
    {
        if (pDrlgWarp->a[i] == nVis)
        {
            pDrlgWarp->b[i] = nWarp;
            return pDrlgWarp;
        }
    }

    if (nId == -1)
    {
        for (int i = 0; i < 8 && nId == -1; ++i)
        {
            if (!pDrlgWarp->a[i] && pDrlgWarp->b[i] == -1)
            {
                nId = i;
            }
        }
    }

    pDrlgWarp->a[nId] = nVis;
    pDrlgWarp->b[nId] = nWarp;
    return pDrlgWarp;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5i64 * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// 0x00000001402F7600
void sub_00000001402F7600(unsigned char nVersion, D2DrlgStrc* pDrlg, const D2DrlgLinkStrc* pDrlgLink, LINKFN pfLink, FLAGFN pfFlag)
{
    D2DrlgLevelLinkDataStrc pLevelLinkData = {};

    for (int i = 0; i < 15; ++i)
        pLevelLinkData.nRand[2][i] = -1;
    for (int i = 0; i < 15; ++i)
        pLevelLinkData.nRand[3][i] = -1;
    for (int i = 0; i < 15; ++i)
        pLevelLinkData.nRand[0][i] = -1;
    for (int i = 0; i < 15; ++i)
        pLevelLinkData.nRand[1][i] = -1;

    pLevelLinkData.pLink = pDrlgLink;
    pLevelLinkData.pSeed = pDrlg->pSeed;

    int i = 0;
    for (const D2DrlgLinkStrc* pEntry = pDrlgLink; pEntry->nLevel; ++pEntry, ++i)
    {
        D2LevelDefBin* pLevelDefBinRecord = DATATBLS_GetLevelDefRecord(nVersion, pEntry->nLevel);

        pLevelLinkData.pLevelCoord[i].nWidth = pLevelDefBinRecord->dwSizeX[pDrlg->nDifficulty];
        pLevelLinkData.pLevelCoord[i].nHeight = pLevelDefBinRecord->dwSizeY[pDrlg->nDifficulty];
    }

    const D2DrlgLinkStrc* pLink = pDrlgLink;
    int nCounter = 0;
    while (pLink->nLevel)
    {
        pLevelLinkData.nIteration = nCounter;
        pLevelLinkData.nCurrentLevel = pLink->nLevel;

        if (!((DRLGLINKFN)pLink->pfLinker)(nVersion, &pLevelLinkData))
        {
            pLevelLinkData.nRand[2][nCounter] = -1;
            pLevelLinkData.nRand[3][nCounter] = -1;
            pLevelLinkData.nRand[0][nCounter] = -1;
            pLevelLinkData.nRand[1][nCounter] = -1;

            --nCounter;
        }
        else if (!pfLink || pfLink(&pLevelLinkData, nCounter))
        {
            ++nCounter;
        }

        pLink = &pDrlgLink[nCounter];
    }

    nCounter = 0;
    pLink = pDrlgLink;
    while (pLink->nLevel)
    {
        const int nLevelId = pLink->nLevel;

        int nVis;
        if (pLink->nLevelLink == -1)
        {
            nVis = 0;
        }
        else
        {
            nVis = pDrlgLink[pLink->nLevelLink].nLevel;
        }

        int nVisEx;
        if (pLink->nLevelLinkEx == -1)
        {
            nVisEx = 0;
        }
        else
        {
            nVisEx = pDrlgLink[pLink->nLevelLinkEx].nLevel;
        }

        D2DrlgLevelStrc* pLevel = DRLG_GetLevel(nVersion, pDrlg, nLevelId);

        pLevel->pLevelCoords = pLevelLinkData.pLevelCoord[nCounter];

        if (pLevel->nDrlgType == 2)
        {
            D2DrlgPresetInfoStrc* pPresetInfo = pLevel->pPreset;
            switch (pLevel->nLevelId)
            {
            case 1:
                pPresetInfo->nDirection = pLevelLinkData.nRand[0][nCounter];
                break;
            case 0x28:
                pPresetInfo->nDirection = pLevelLinkData.nRand[0][nCounter + 1];
                break;
            }
        }

        if (pLevel->nLevelId == 6)
        {
            D2DrlgLevelStrc* pOuterLevel = DRLG_GetLevel(nVersion, pDrlg, 27);
            D2DrlgPresetInfoStrc* pPresetInfo = pOuterLevel->pPreset;
            switch (pLevelLinkData.nRand[0][nCounter])
            {
            case 1:
                pPresetInfo->nDirection = (SEED_RollRandomNumber(&pDrlg->pSeed) & 1) ? 1 : 2;
                break;
            case 3:
                pPresetInfo->nDirection = ~SEED_RollRandomNumber(&pDrlg->pSeed) & 1;
                break;
            }
        }

        if (pfFlag)
        {
            pfFlag((Unit_1402F7490*)pLevel, nCounter, pLevelLinkData.nRand[0]);
        }

        if (pDrlg->nAct != 4)
        {
            if (nVis)
            {
                Node_140259460* pDrlgWarp1 = sub_0000000140259460(nVersion, (Owner*)pDrlg, nLevelId);
                Node_140259460* pDrlgWarp2 = sub_0000000140259460(nVersion, (Owner*)pDrlg, nVis);
                DRLG_SetWarpId(pDrlgWarp1, nVis, -1, -1);
                DRLG_SetWarpId(pDrlgWarp2, nLevelId, -1, -1);
            }

            if (nVisEx)
            {
                Node_140259460* pDrlgWarp1 = sub_0000000140259460(nVersion, (Owner*)pDrlg, nLevelId);
                Node_140259460* pDrlgWarp2 = sub_0000000140259460(nVersion, (Owner*)pDrlg, nVisEx);
                DRLG_SetWarpId(pDrlgWarp1, nVisEx, -1, -1);
                DRLG_SetWarpId(pDrlgWarp2, nLevelId, -1, -1);
            }
        }

        ++nCounter;
        pLink = &pDrlgLink[nCounter];
    }
}
