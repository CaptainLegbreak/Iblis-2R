// Iblis-Codex's DRLGOUTPLACE_CreateLevelConnections (1.14d 0x00678AD0, Source/D2Common/DRLG/OutPlace.cpp), D2R form,
// with the five per-act helpers inlined.
#include "D2Assert.h"

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgOutdoorInfoStrc
{
    unsigned int dwFlags;               // 0x00
};

struct D2DrlgStrc;

struct D2DrlgLevelStrc
{
    int nDrlgType;                      // 0x00
    char unk0x04[0x14];
    D2DrlgOutdoorInfoStrc* pOutdoors;   // 0x18
    char unk0x20[4];
    D2DrlgCoordStrc pLevelCoords;       // 0x24
    char unk0x34[0x184];
    D2DrlgLevelStrc* pNextLevel;        // 0x1B8
    char unk0x1C0[8];
    D2DrlgStrc* pLevel1C8;              // 0x1C8 drlg
    char unk0x1D0[0x28];
    int nLevelId;                       // 0x1F8
};

struct D2DrlgStrc
{
    char unk0x000[0x830];
    unsigned char nDifficulty;          // 0x830
    char unk0x831[0x37];
    D2DrlgLevelStrc* pLevel;            // 0x868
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

struct D2DrlgLinkStrc;
struct Layout_1402F6E90;
struct Unit_1402F7490;

int sub_00000001402F6E90(Layout_1402F6E90* pThis, int nIndex);   // 0x00000001402F6E90
int sub_00000001402F6FE0(Layout_1402F6E90* pThis, int nIndex);   // 0x00000001402F6FE0
int sub_00000001402F7120(const void* storage, int count);   // 0x00000001402F7120
int sub_00000001402F71D0(const void* storage, int count);   // 0x00000001402F71D0
int sub_00000001402F7280(const void* storage, int count);   // 0x00000001402F7280
int sub_00000001402F7330(const void* storage, int count);   // 0x00000001402F7330
int sub_00000001402F73E0(const void* storage, int count);   // 0x00000001402F73E0
void sub_00000001402F7490(Unit_1402F7490* pUnit, int nIndex, const int* aValues);   // 0x00000001402F7490

typedef int (*LINKFN)(const void* storage, int count);
typedef void (*FLAGFN)(Unit_1402F7490* pUnit, int nIndex, const int* aValues);

void sub_00000001402F7600(unsigned char nVersion, D2DrlgStrc* pDrlg, const D2DrlgLinkStrc* pDrlgLink, LINKFN pfLink, FLAGFN pfFlag);   // 0x00000001402F7600
D2DrlgLevelStrc* sub_0000000140258560(unsigned char, D2DrlgStrc*, int); // 0x0000000140258560
// iblis: differs other units give it placeholder types (Item*, Owner*); it allocates the level that DRLG_GetLevel returns, as 0x1402EBAC0 and 0x140304F10 declare it
void DRLGOUTPLACE_SetOverlapWarps(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId);   // 0x00000001402F7C70
void DRLGOUTPLACE_AddLevelOrths(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId);   // 0x00000001402F7E20
D2DrlgLevelStrc* sub_00000001402F8150(unsigned char nVersion, D2DrlgLevelStrc* pLevel);   // 0x00000001402F8150
void sub_00000001402F9840(unsigned char nVersion, D2DrlgLevelStrc* pLevel);   // 0x00000001402F9840

extern const D2DrlgLinkStrc gAct5OutdoorDrlgLink[];   // 0x00000001416420D0
extern const D2DrlgLinkStrc gAct5TundraDrlgLink[];   // 0x0000000141642410
extern const D2DrlgLinkStrc gAct5UbersDrlgLink[];   // 0x00000001416422A0
extern const D2DrlgLinkStrc gAct4OutdoorDrlgLink[];   // 0x0000000141642920
extern const D2DrlgLinkStrc gAct4ChaosSanctumDrlgLink[];   // 0x0000000141641DF0
extern const D2DrlgLinkStrc gAct2OutdoorDrlgLink[];   // 0x00000001416427B0
extern const D2DrlgLinkStrc gAct2CanyonDrlgLink[];   // 0x0000000141641F60
extern const D2DrlgLinkStrc gAct1WildernessDrlgLink[];   // 0x0000000141642640
extern const D2DrlgLinkStrc gAct1MonasteryDrlgLink[];   // 0x0000000141642A90
extern unsigned int gnDrlgLinkFlags;   // 0x0000000141EDBB94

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
    D2DataTables* pTables = g_aDataTables[nVersion].tables;
    if (nLevelId >= pTables->nLevelsCount)
    {
        return nullptr;
    }
    return &pTables->pLevelDefs[nLevelId];
}

inline void DRLGOUTPLACE_CreateAct1LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402F7600(nVersion, pDrlg, gAct1WildernessDrlgLink, (LINKFN)sub_00000001402F6E90, sub_00000001402F7490);
    sub_00000001402F7600(nVersion, pDrlg, gAct1MonasteryDrlgLink, (LINKFN)sub_00000001402F6FE0, sub_00000001402F7490);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 1, 0x11);
}

inline void DRLGOUTPLACE_CreateAct2LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402F7600(nVersion, pDrlg, gAct2OutdoorDrlgLink, sub_00000001402F7120, nullptr);
    sub_00000001402F7600(nVersion, pDrlg, gAct2CanyonDrlgLink, sub_00000001402F71D0, nullptr);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 0x28, 0x2E);
}

inline void DRLGOUTPLACE_CreateAct3LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    D2DrlgLevelStrc* pLevel = DRLG_GetLevel(nVersion, pDrlg, 75);
    D2LevelDefBin* pDef = DATATBLS_GetLevelDefRecord(nVersion, 75);
    pLevel->pLevelCoords.nPosX = pDef->dwOffsetX;
    pLevel->pLevelCoords.nPosY = pDef->dwOffsetY;
    pLevel->pLevelCoords.nWidth = pDef->dwSizeX[pDrlg->nDifficulty];
    pLevel->pLevelCoords.nHeight = pDef->dwSizeY[pDrlg->nDifficulty];
    pLevel = sub_00000001402F8150(nVersion, pLevel);
    sub_00000001402F9840(nVersion, pLevel);
    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 75, 83);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 75, 83);
}

inline void DRLGOUTPLACE_CreateAct4LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402F7600(nVersion, pDrlg, gAct4OutdoorDrlgLink, sub_00000001402F7330, nullptr);
    sub_00000001402F7600(nVersion, pDrlg, gAct4ChaosSanctumDrlgLink, sub_00000001402F73E0, nullptr);
    DRLG_GetLevel(nVersion, pDrlg, 0x68)->pOutdoors->dwFlags |= gnDrlgLinkFlags;
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 0x67, 0x6A);
}

inline void DRLGOUTPLACE_CreateAct5LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402F7600(nVersion, pDrlg, gAct5OutdoorDrlgLink, nullptr, nullptr);
    sub_00000001402F7600(nVersion, pDrlg, gAct5TundraDrlgLink, nullptr, nullptr);

    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6F, 0x70);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 0x6F, 0x70);

    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6E, 0x6F);
    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6D, 0x6E);

    sub_00000001402F7600(nVersion, pDrlg, gAct5UbersDrlgLink, sub_00000001402F7280, nullptr);
}

// 0x00000001402F9990
void DRLGOUTPLACE_CreateLevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg, unsigned char nAct)
{
    switch (nAct)
    {
    case 0:
        DRLGOUTPLACE_CreateAct1LevelConnections(nVersion, pDrlg);
        break;
    case 1:
        DRLGOUTPLACE_CreateAct2LevelConnections(nVersion, pDrlg);
        break;
    case 2:
        DRLGOUTPLACE_CreateAct3LevelConnections(nVersion, pDrlg);
        break;
    case 3:
        DRLGOUTPLACE_CreateAct4LevelConnections(nVersion, pDrlg);
        break;
    case 4:
        DRLGOUTPLACE_CreateAct5LevelConnections(nVersion, pDrlg);
        break;
    }
}
