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
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2DrlgLinkStrc;
struct Layout_1402AF080;
struct Unit_1402AF680;

int sub_00000001402AF080(Layout_1402AF080* pThis, int nIndex);   // 0x00000001402AF080
int sub_00000001402AF1D0(Layout_1402AF080* pThis, int nIndex);   // 0x00000001402AF1D0
int sub_00000001402AF310(const void* storage, int count);   // 0x00000001402AF310
int sub_00000001402AF3C0(const void* storage, int count);   // 0x00000001402AF3C0
int sub_00000001402AF470(const void* storage, int count);   // 0x00000001402AF470
int sub_00000001402AF520(const void* storage, int count);   // 0x00000001402AF520
int sub_00000001402AF5D0(const void* storage, int count);   // 0x00000001402AF5D0
void sub_00000001402AF680(Unit_1402AF680* pUnit, int nIndex, const int* aValues);   // 0x00000001402AF680

typedef int (*LINKFN)(const void* storage, int count);
typedef void (*FLAGFN)(Unit_1402AF680* pUnit, int nIndex, const int* aValues);

void sub_00000001402AF7F0(unsigned char nVersion, D2DrlgStrc* pDrlg, const D2DrlgLinkStrc* pDrlgLink, LINKFN pfLink, FLAGFN pfFlag);   // 0x00000001402AF7F0
D2DrlgLevelStrc* sub_0000000140211B60(unsigned char, D2DrlgStrc*, int); // 0x0000000140211B60
// iblis: differs other units give it placeholder types (Item*, Owner*); it allocates the level that DRLG_GetLevel returns, as 0x1402A3CB0 and 0x1402BC320 declare it
void DRLGOUTPLACE_SetOverlapWarps(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId);   // 0x00000001402AFE60
void DRLGOUTPLACE_AddLevelOrths(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId);   // 0x00000001402B0010
D2DrlgLevelStrc* sub_00000001402B0340(unsigned char nVersion, D2DrlgLevelStrc* pLevel);   // 0x00000001402B0340
void sub_00000001402B1A30(unsigned char nVersion, D2DrlgLevelStrc* pLevel);   // 0x00000001402B1A30

extern const D2DrlgLinkStrc gAct5OutdoorDrlgLink[];   // 0x0000000141570260
extern const D2DrlgLinkStrc gAct5TundraDrlgLink[];   // 0x0000000141570430
extern const D2DrlgLinkStrc gAct5UbersDrlgLink[];   // 0x00000001415705A0
extern const D2DrlgLinkStrc gAct4OutdoorDrlgLink[];   // 0x0000000141570AB0
extern const D2DrlgLinkStrc gAct4ChaosSanctumDrlgLink[];   // 0x000000014156FF70
extern const D2DrlgLinkStrc gAct2OutdoorDrlgLink[];   // 0x00000001415707D0
extern const D2DrlgLinkStrc gAct2CanyonDrlgLink[];   // 0x00000001415700F0
extern const D2DrlgLinkStrc gAct1WildernessDrlgLink[];   // 0x0000000141570940
extern const D2DrlgLinkStrc gAct1MonasteryDrlgLink[];   // 0x0000000141570C20
extern unsigned int gnDrlgLinkFlags;   // 0x0000000141DEC92C

inline D2DrlgLevelStrc* DRLG_GetLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgLevelStrc* pLevel = pDrlg->pLevel; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            return pLevel;
        }
    }
    return sub_0000000140211B60(nVersion, pDrlg, nLevelId);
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
    sub_00000001402AF7F0(nVersion, pDrlg, gAct1WildernessDrlgLink, (LINKFN)sub_00000001402AF080, sub_00000001402AF680);
    sub_00000001402AF7F0(nVersion, pDrlg, gAct1MonasteryDrlgLink, (LINKFN)sub_00000001402AF1D0, sub_00000001402AF680);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 1, 0x11);
}

inline void DRLGOUTPLACE_CreateAct2LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402AF7F0(nVersion, pDrlg, gAct2OutdoorDrlgLink, sub_00000001402AF310, nullptr);
    sub_00000001402AF7F0(nVersion, pDrlg, gAct2CanyonDrlgLink, sub_00000001402AF3C0, nullptr);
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
    pLevel = sub_00000001402B0340(nVersion, pLevel);
    sub_00000001402B1A30(nVersion, pLevel);
    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 75, 83);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 75, 83);
}

inline void DRLGOUTPLACE_CreateAct4LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402AF7F0(nVersion, pDrlg, gAct4OutdoorDrlgLink, sub_00000001402AF520, nullptr);
    sub_00000001402AF7F0(nVersion, pDrlg, gAct4ChaosSanctumDrlgLink, sub_00000001402AF5D0, nullptr);
    DRLG_GetLevel(nVersion, pDrlg, 0x68)->pOutdoors->dwFlags |= gnDrlgLinkFlags;
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 0x67, 0x6A);
}

inline void DRLGOUTPLACE_CreateAct5LevelConnections(unsigned char nVersion, D2DrlgStrc* pDrlg)
{
    sub_00000001402AF7F0(nVersion, pDrlg, gAct5OutdoorDrlgLink, nullptr, nullptr);
    sub_00000001402AF7F0(nVersion, pDrlg, gAct5TundraDrlgLink, nullptr, nullptr);

    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6F, 0x70);
    DRLGOUTPLACE_AddLevelOrths(nVersion, pDrlg, 0x6F, 0x70);

    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6E, 0x6F);
    DRLGOUTPLACE_SetOverlapWarps(nVersion, pDrlg, 0x6D, 0x6E);

    sub_00000001402AF7F0(nVersion, pDrlg, gAct5UbersDrlgLink, sub_00000001402AF470, nullptr);
}

// 0x00000001402B1B80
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
