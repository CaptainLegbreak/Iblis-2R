// iblis: std:c++17
#include "D2Assert.h"
#include <new>
struct D2ClientStrc;
#include <string.h>

struct D2UnitStrc;

struct D2TerrorChangeStrc
{
    int nKey;                               // 0x00
    int nAmount;                            // 0x04
    int nMode;                              // 0x08
};

struct D2TerrorChangesStrc
{
    D2TerrorChangeStrc* pData;              // 0x00
    unsigned long long nSize;               // 0x08

    D2TerrorChangeStrc* begin() { return pData; }
    D2TerrorChangeStrc* end() { return pData + nSize; }
    unsigned long long size() { return nSize; }
};

struct Table_1403E1680
{
    int nUnk0;                              // 0x00
    char p04[0x6C];
};

struct D2HeraldTierStrc
{
    int nLife;                              // 0x00
    int nDamage;                            // 0x04
    int nExtra;                             // 0x08
    char p0C[0xC];
    Table_1403E1680 tMinions;               // 0x18
    int nMinUMods;                          // 0x88
    int nMaxUMods;                          // 0x8C
    D2TerrorChangesStrc tChanges;           // 0x90
    char pA0[0x30];
};

struct D2MonsterRegionStrc
{
    char p000[0x2C8];
    int nUniques;                           // 0x2C8
    int nSpawned;                           // 0x2CC
    char p2D0[0x18];
    bool bDesecrated;                       // 0x2E8
    char p2E9[0x1F];
    float flHeraldChance;                   // 0x308
    char p30C[0x4];
    D2TerrorChangesStrc tChanges;           // 0x310
    char p320[0x30];
    D2HeraldTierStrc* pHeraldTiers;         // 0x350
    unsigned long long nHeraldTiers;        // 0x358
};

struct D2TerrorLevelStrc
{
    int nLevelId;                           // 0x00
    char p04[0xC];
};

struct D2TerrorZonesStrc
{
    D2TerrorLevelStrc* pData;               // 0x00000
    unsigned long long nSize;               // 0x00008
    char p10[0x11E10];
    unsigned int nHeralds;                  // 0x11E20
    int nHeraldTier;                        // 0x11E24
    char p11E28[0x2C];
};

struct D2GameStrc
{
    char p000[0x101];
    unsigned char b101;                     // 0x101
    char p102[0x2];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwGameType;                               // 0x108
    char p10C[0x2C];
    D2ClientStrc* pClientList;              // 0x138
    int nClients;                           // 0x140
    char p144[0x28];
    int nSkillUseCounter;                   // 0x16C
    unsigned int dwGameFrame;               // 0x170
    char p174[0x5C];
    D2MonsterRegionStrc* pMonReg[1];         // 0x1D0
    char p1D8[0x5648];
    D2TerrorZonesStrc tTerrorZones;         // 0x5820
    int bUberMephistoDead;                  // 0x17674
    int bUberDiabloDead;                    // 0x17678
    int bUberBaalDead;                      // 0x1767C
};

struct D2AiControlStrc
{
    char p000[0x38];
    unsigned short nAiFlags;                  // 0x038
    char p03A[0xA];
    int aParams[3];                         // 0x044
    char p050[0x10];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int dwOwnerTypeEx;                      // 0x06C
};

// The game a monster counts for: its own, or the one a fight like the Pandemonium's gives it.
struct GameInfoBase_1403DE390
{
    unsigned char nDifficulty;              // 0x00
    unsigned char nVersion;                 // 0x01
    int n04;                                // 0x04
};

struct GameInfo_1403DE390 : GameInfoBase_1403DE390
{
    unsigned char b08;                      // 0x08
};

struct MonsterInfo_1403DE390
{
    GameInfo_1403DE390 tGame;               // 0x00
    int n0C, n10, n14, n18, n1C, n20, n24, n28, n2C, n30, n34;
};

struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x4];
    unsigned char aUMods[10];               // 0x020
    char p02A[0x6];
    D2AiControlStrc* pAiControl;            // 0x030
    char p038[0x28];
    void* pRoomCoordList;                   // 0x060
    char p068[0x4];
    int nOwnerIndex;                        // 0x06C
    unsigned short wMonsterFlags;           // 0x070
    char p072[0x6];
    MonsterInfo_1403DE390 tInfo;            // 0x078
};

struct StatList
{
    char p000[0x1C];
    int flags;                              // 0x01C
    char p020[0x48];
    StatList* previous;                    // 0x068
    char p070[0x20];
    StatList* last;                  // 0x090
    StatList* lastDynamic;                     // 0x098
    char p0A0[0xA50];
    unsigned int aBits[16];                 // 0xAF0
};

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short nFracX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFracY;                  // 0x04
    unsigned short nY;                      // 0x06
};

struct D2StaticCoordsStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticCoordsStrc* pStaticPath;
    };
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x88];
    unsigned int dwDropItemCode;                // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1400C5F30
{
    char p000[0xBC];
    unsigned int dwRangeCalc;               // 0x0BC
    char p0C0[0x10C];
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nFlagCount;                         // 0x298
    char p29C[0x13C];
    const unsigned int* pAiTable;           // 0x3D8
    char p3E0[0xD40];
    Record_1400C5F30* pMissileRecords;        // 0x1120
    unsigned long long nMissileRecords;       // 0x1128
    char p1130[0x320];
    int nMonUMods;                          // 0x1450
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// The bit masks as the link knew them, so that their values end up in the code.
static const int g_aMasks[32] = {
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000,
    0x10000000, 0x20000000, 0x40000000, static_cast<int>(0x80000000),
};

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int DATATBLS_GetNumStates(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nFlagCount;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int UNITS_CheckFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlagEx & dwFlag) ? 1 : 0;
}

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & dwFlag) ? 1 : 0;
}

// UnitIsDead
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlag(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 1:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (UNITS_CheckFlagEx(pUnit, 0x4000000))
        return 1;
    return 0;
}

// StatsCheckState
inline int STATLIST_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    if (!(pStats->flags & 0x80000000))
        return 0;
    if (nState < 0 || nState >= 0x1FF)
        return 0;
    return pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return 0;
    return STATLIST_CheckState(pUnit, nState);
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline int MONSTERS_CheckMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return (pData->wMonsterFlags & nFlag) ? 1 : 0;
}

inline bool MONSTERS_GetInfo(D2UnitStrc* pUnit, MonsterInfo_1403DE390* pInfo)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    *pInfo = pData->tInfo;
    return true;
}

inline GameInfo_1403DE390 SUNIT_GetGameInfo(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameInfo_1403DE390 tInfo;
    tInfo.nDifficulty = pGame->nSlot;
    tInfo.b08 = pGame->b101;
    tInfo.nVersion = pGame->nItemsTxtVersion;
    tInfo.n04 = pGame->dwGameType;
    if (UNITS_GetUnitType(pUnit) == 1 && MONSTERS_CheckMonsterFlag(pUnit, 4))
    {
        MonsterInfo_1403DE390 tOwn;
        if (MONSTERS_GetInfo(pUnit, &tOwn))
            tInfo = tOwn.tGame;
    }
    return tInfo;
}

inline StatList* STATLIST_FindList(StatList* pStats, unsigned int dwFlags)
{
    if (!pStats)
        return nullptr;
    StatList* p = pStats;
    if (p->flags & 0x80000000)
    {
        if (dwFlags & 0x2000)
            p = p->lastDynamic;
        else
            p = p->last;
    }
    dwFlags &= ~0x2000u;
    while (p)
    {
        if (p->flags & dwFlags)
            return p;
        p = p->previous;
    }
    return nullptr;
}

inline StatList* STATLIST_GetUnitList(D2UnitStrc* pUnit, unsigned int dwFlags)
{
    if (!pUnit)
        return nullptr;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (!(pStats->flags & 0x80000000))
        return nullptr;
    return STATLIST_FindList(pStats, dwFlags);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

// Steps the seed and returns the new low half.
inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// The same, with the low half read back from the seed.
inline unsigned int SEED_RollRead(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline unsigned int GAME_NewCastId(D2GameStrc* pGame)
{
    if (!pGame)
        return ~0u;
    unsigned int nCastId = pGame->nSkillUseCounter + 1;
    if (nCastId == 0x7FFFFFFF)
        nCastId = 1;
    pGame->nSkillUseCounter = nCastId;
    return nCastId;
}

struct Record_1400DD5D0;
struct StatRecord;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, reinterpret_cast<StatRecord*>(pRecord));
}

void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline UnitEvent* UNITS_GetEvents(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->pLinkedUnits;
}

inline void EVENT_RemoveAll(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = UNITS_GetEvents(pUnit);
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}

inline bool MONSTERS_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    if (pData->nTypeFlags & nFlag)
        return true;
    return false;
}

inline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->nTypeFlags |= nFlag;
    else
        pData->nTypeFlags &= ~nFlag;
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline int AI_GetParam(D2UnitStrc* pUnit, int nParam)
{
    D2AiControlStrc* pAi = MONSTERS_GetAiControl(pUnit);
    if (pAi)
    {
        switch (nParam)
        {
        case 1:
            return pAi->aParams[0];
        case 2:
            return pAi->aParams[1];
        case 3:
            return pAi->aParams[2];
        }
        return 0;
    }
    return 0;
}

inline void AI_SetParam(D2UnitStrc* pUnit, int nParam, int nValue)
{
    D2AiControlStrc* pAi = MONSTERS_GetAiControl(pUnit);
    if (pAi)
    {
        switch (nParam)
        {
        case 1:
            pAi->aParams[0] = nValue;
            break;
        case 2:
            pAi->aParams[1] = nValue;
            break;
        case 3:
            pAi->aParams[2] = nValue;
            break;
        }
    }
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= dwFlag;
    else
        pUnit->dwFlagEx &= ~dwFlag;
}

struct Record_1400670E0
{
    char p000[0x3C];
    unsigned char nMonStatsFlags[4];        // 0x03C
    char p040[0x47];
    unsigned char nUnk87;                   // 0x087
};
struct MonsterStats
{
    char p000[0x8];
    char nSizeX;                            // 0x008
    char p009[0x1];
    unsigned char nSpawnCol;                // 0x00A
};
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct ObjectsTxt_1403E51F0
{
    char p00[0x6];
    unsigned char nFlags;                   // 0x06
};
struct Spot_1403E51F0
{
    char p00[0x8];
    int nX;                                 // 0x08, in tiles, from the room's corner
    int nY;                                 // 0x0C
    char p10[0x10];
    ObjectsTxt_1403E51F0* pInfo;            // 0x20
    char p28[0x20];
};
struct Spots_1403E51F0
{
    char p00[0x20];
    Spot_1403E51F0* pSpots;                 // 0x20
    int nSpots;                             // 0x28
};
struct Offset_1403E51F0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const Offset_1403E51F0 g_0000000141647380[4];   // 0x0000000141647380
struct D2ActiveRoomStrc
{
    void* p000;
    Spots_1403E51F0* pSpots;                // 0x008
    char p010[0x8];
    D2DrlgRoomStrc* data;                   // 0x018
    char p020[0x60];
    D2DrlgCoordsStrc tCoords;               // 0x080
    D2SeedStrc tSeed;                       // 0x0A0
};
struct RectStrc
{
    int left;                               // 0x00
    int top;                                // 0x04
    int right;                              // 0x08
    int bottom;                             // 0x0C
};
struct PointStrc
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct D2RoomCoordListStrc
{
    RectStrc tBox[2];                       // 0x00
    int n20;                                // 0x20
    int n24;                                // 0x24
    int nIndex;                             // 0x28
};
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    D2RoomCoordListStrc* pRoomCoordList;    // 0x10
    int nMonsterId;                         // 0x18
    int nAnimMode;                          // 0x1C
    int nUnitGUID;                          // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                    // 0x2C
    unsigned short nFlags;                  // 0x30
    void* p38;                              // 0x38
};
struct MonsterInit_1403E3D80
{
    unsigned short nFlags = 0;              // 0x00
    void* p08 = nullptr;                    // 0x08
};
struct UnitInit_1403E3D80
{
    MonsterInit_1403E3D80* pMonster = nullptr;   // 0x00
};
struct Defaults_14027B070
{
    int n00;                                // 0x00
    unsigned int nMaxHeralds;               // 0x04
    int nMaxHeraldTier;                     // 0x08
};
struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x00
    int nBottom;                            // 0x04
    int nRight;                             // 0x08
    int nTop;                               // 0x0C
    D2BoundingBoxStrc(int nX, int nY, unsigned int nSizeX, unsigned int nSizeY)
    {
        nLeft = nX - (nSizeX >> 1);
        nRight = nLeft + nSizeX - 1;
        nBottom = nY - (nSizeY >> 1);
        nTop = nBottom + nSizeY - 1;
    }
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
MonsterStats* sub_0000000140067150(unsigned char nVersion, int nId);   // 0x0000000140067150
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
int sub_00000001401F8120(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001401F8120
D2RoomCoordListStrc* sub_00000001401F81F0(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001401F81F0
int sub_0000000140447D00(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6);   // 0x0000000140447D00
unsigned short sub_0000000140263540(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263A70
void* sub_000000014032B170(int nType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nAllocFlags, int nMode, int nArg9, void* pArg10);   // 0x000000014032B170
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x000000014032E850
// iblis: differs the alignment is a byte here (mov dl, 2)
void sub_00000001403E36B0(D2UnkMonCreateStrc* pCreate, D2UnitStrc* pUnit);   // 0x00000001403E36B0
void sub_00000001403E2EC0(D2UnkMonCreateStrc* pCreate, D2UnitStrc* pUnit);   // 0x00000001403E2EC0
void MONSTERSPAWN_SpawnMinionParty(D2UnkMonCreateStrc* pCreate, D2UnitStrc* pUnit);   // 0x00000001403E2AB0
bool sub_00000001403E1120(D2UnitStrc* pUnit, unsigned short nFlags);   // 0x00000001403E1120
Defaults_14027B070* sub_000000014027B070(unsigned char nVersion, int nIndex);   // 0x000000014027B070

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(D2DrlgCoordsStrc));
        return;
    }
    *pCoords = pRoom->tCoords;
}

inline void DUNGEON_GameTileToSubtileCoords(int* pX, int* pY)
{
    *pX *= 5;
    *pY *= 5;
}

inline D2SeedStrc* DUNGEON_GetRoomSeed(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        return &pRoom->tSeed;
    return nullptr;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline bool SEED_RollBit(D2SeedStrc* pSeed)
{
    return (SEED_Roll(pSeed) & 1) != 0;
}

inline bool SEED_RollBitRead(D2SeedStrc* pSeed)
{
    return (SEED_RollRead(pSeed) & 1) != 0;
}


inline unsigned int SEED_RollUnion(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline float SEED_RollFloat(D2SeedStrc* pSeed)
{
    return SEED_RollUnion(pSeed) * 2.3283064365386963e-10f;
}

inline bool PointInRect(const RectStrc* pRect, PointStrc tPoint)
{
    return pRect->left <= tPoint.x && tPoint.x < pRect->right && pRect->top <= tPoint.y && tPoint.y < pRect->bottom;
}

inline unsigned short COLLISION_CheckMaskWithSize(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, int nMask)
{
    switch (nSize)
    {
    case 0:
        return sub_0000000140263330(pRoom, nX, nY, nMask);
    case 1:
        return sub_0000000140263330(pRoom, nX, nY, nMask);
    case 2:
        return COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX, nY, nMask);
    case 3:
    {
        D2BoundingBoxStrc tBox(nX, nY, 3, 3);
        return sub_0000000140263540(pRoom, &tBox, nMask);
    }
    default:
        return 0xFFFF;
    }
}

inline void MONSTERS_SetMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag, int bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->wMonsterFlags |= nFlag;
    else
        pData->wMonsterFlags &= ~nFlag;
}

inline D2MonsterRegionStrc* MONSTERREGION_Get(D2MonsterRegionStrc** ppRegions, int nLevelId)
{
    return ppRegions[nLevelId];
}

inline void MONSTERREGION_RegisterSpawnedMonster(D2MonsterRegionStrc** ppRegions, D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit, int bNeverCount)
{
    if (bNeverCount)
    {
        MONSTERS_SetMonsterFlag(pUnit, 2, 1);
        return;
    }
    D2MonsterRegionStrc* pRegion = MONSTERREGION_Get(ppRegions, DUNGEON_GetLevelIdFromRoom(pRoom));
    ++pRegion->nSpawned;
}

inline void MONSTERS_SetRoomCoordList(D2UnitStrc* pUnit, D2RoomCoordListStrc* pList)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    if (!pUnit->pMonsterData)
        return;
    pUnit->pMonsterData->pRoomCoordList = pList;
}

inline bool HasLevel(D2TerrorLevelStrc* pBegin, D2TerrorLevelStrc* pEnd, int nLevelId)
{
    for (D2TerrorLevelStrc* p = pBegin; p != pEnd; ++p)
    {
        if (p->nLevelId == nLevelId)
            return true;
    }
    return false;
}

inline bool GAME_IsLevelDesecrated(D2GameStrc* pGame, int nLevelId)
{
    D2MonsterRegionStrc* pRegion = MONSTERREGION_Get(pGame->pMonReg, nLevelId);
    if (!pRegion)
        return false;
    D2TerrorZonesStrc* pZones = &pGame->tTerrorZones;
    const bool bInArray = HasLevel(pZones->pData, pZones->pData + pZones->nSize, nLevelId);
    const bool bDesecrated = pRegion->bDesecrated;
    if (bInArray != bDesecrated)
        return false;
    return bInArray;
}

inline float GAME_GetHeraldChance(D2GameStrc* pGame, int nLevelId)
{
    if (GAME_IsLevelDesecrated(pGame, nLevelId))
    {
        D2MonsterRegionStrc* pRegion = MONSTERREGION_Get(pGame->pMonReg, nLevelId);
        return pRegion->flHeraldChance;
    }
    return 0.0f;
}

inline unsigned int DATATBLS_GetMaxHeralds(unsigned char nVersion, int nDifficulty)
{
    Defaults_14027B070* pRecord = sub_000000014027B070(nVersion, nDifficulty);
    if (!pRecord)
        return 0;
    return pRecord->nMaxHeralds;
}

inline bool MONSTERUNIQUE_RollHerald(D2GameStrc* pGame, D2SeedStrc* pSeed, float flChance)
{
    D2TerrorZonesStrc* pZones = &pGame->tTerrorZones;
    if (pZones->nHeralds <= 0)
        return false;
    const unsigned int nMax = DATATBLS_GetMaxHeralds(pGame->nItemsTxtVersion, pGame->nSlot);
    if (nMax <= 0)
    {
        pZones->nHeralds = 0;
        return false;
    }
    if (0.0f >= flChance)
        return false;
    const float flRoll = SEED_RollFloat(pSeed) * 100.0f;
    return flChance >= flRoll;
}


inline unsigned int SEED_RollLimitedUnion(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollUnion(pSeed) % (unsigned int)nMax;
    return SEED_RollUnion(pSeed) & (nMax - 1);
}

inline bool DUNGEON_GetRoomCoordinatesIf(const D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
        return false;
    *pCoords = pRoom->tCoords;
    return true;
}

// Finds a free place at one of the room's marked spots, starting from a random one.
// 0x00000001403E51F0
static __declspec(noinline) int MONSTERSPAWN_FindFloorPosition(void* pGame, D2ActiveRoomStrc* pRoom, int* pX, int* pY)
{
    if (!pRoom || !pRoom->pSpots)
        return 0;
    Spot_1403E51F0* const pSpots = pRoom->pSpots->pSpots;
    const int nSpots = pRoom->pSpots->nSpots;
    if (!pSpots || !nSpots)
        return 0;
    int nFirst = SEED_RollLimitedUnion(&pRoom->tSeed, nSpots);
    D2DrlgCoordsStrc tCoords;
    if (!DUNGEON_GetRoomCoordinatesIf(pRoom, &tCoords))
        return 0;

    int nSpot = nFirst ? nFirst : 1;
    const int nLast = nSpot - 1;
    while (nSpot != nLast)
    {
        const Spot_1403E51F0* const pSpot = &pSpots[nSpot];
        if (pSpot->pInfo && pSpot->pInfo->nFlags & 2)
        {
            const int nX = (tCoords.nTileX + pSpot->nX) * 5 + 3;
            const int nY = (tCoords.nTileY + pSpot->nY) * 5 + 3;
            if (!sub_0000000140263330(pRoom, nX, nY, 0x100))
            {
                for (int i = 0; i < 4; ++i)
                {
                    if (!COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX + g_0000000141647380[i].nX, nY + g_0000000141647380[i].nY, 0x1C09))
                    {
                        *pX = nX;
                        *pY = nY;
                        return 1;
                    }
                }
            }
        }
        nSpot = (unsigned int)(nSpot + 1) % (unsigned int)nSpots;
    }
    return 0;
}

struct IAllocator_415AEB00
{
    virtual void* Reserved();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzAllocator;
struct BlzAllocatorTable
{
    void (*pfReserved)(BlzAllocator*);
    void* (*pfAlloc)(BlzAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
struct BlzAllocator
{
    const BlzAllocatorTable* pTable;        // 0x00
};

struct IntPair
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                    // 0x00
    IntPair tPair;                          // 0x08

    BlzIntHashNode(BlzIntHashNode* pNext_, const IntPair& tPair_) : pNext(pNext_), tPair(tPair_) {}
};

inline BlzIntHashNode* BLZ_AllocNode()
{
    BlzAllocator* pAllocator = reinterpret_cast<BlzAllocator*>(sub_0000000140B3AC60());
    auto pfAlloc = pAllocator->pTable->pfAlloc;
    return static_cast<BlzIntHashNode*>(pfAlloc(pAllocator, sizeof(BlzIntHashNode), 16));
}
inline void CopyList(BlzIntHashNode** ppBucket, const BlzIntHashNode* pNode)
{
    for (; pNode; pNode = pNode->pNext)
    {
        BlzIntHashNode* pNew = BLZ_AllocNode();
        new (pNew) BlzIntHashNode(*ppBucket, pNode->tPair);
        *ppBucket = pNew;
    }
}

inline void CopyList2(BlzIntHashNode** ppTo, BlzIntHashNode* const* ppFrom, unsigned long long i)
{
    for (const BlzIntHashNode* pNode = ppFrom[i]; pNode; pNode = pNode->pNext)
    {
        BlzIntHashNode* pNew = BLZ_AllocNode();
        new (pNew) BlzIntHashNode(ppTo[i], pNode->tPair);
        ppTo[i] = pNew;
    }
}

inline void CopyNodes(BlzIntHashNode** ppTo, BlzIntHashNode* const* ppFrom, unsigned long long nBuckets)
{
    for (unsigned long long i = 0; i < nBuckets; ++i)
        CopyList(&ppTo[i], ppFrom[i]);
}
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct BlzIntHashTable;
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40

struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode** ppBuckets;               // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BlzIntHashTable()
    {
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    } 

    BlzIntHashTable(const BlzIntHashTable& tOther)
    {
        nBucketCount = tOther.nBucketCount;
        nSize = tOther.nSize;
        ppBuckets = nullptr;
        fMaxLoadFactor = tOther.fMaxLoadFactor;
        sub_0000000140086A40_Rehash(this, nBucketCount);
        if (tOther.ppBuckets)
        {
            unsigned long long n = nBucketCount;
            BlzIntHashNode* const* ppFrom = tOther.ppBuckets;
            if (n)
            {
                const long long nApart = (char*)ppBuckets - (char*)ppFrom;
                do
                {
                    CopyList((BlzIntHashNode**)((char*)ppFrom + nApart), *ppFrom);
                    ++ppFrom;
                } while (--n);
            }
        }
    }

    ~BlzIntHashTable()
    {
        Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this));
    }

    void clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                BlzIntHashNode* pNode = ppBuckets[i];
                while (pNode)
                {
                    BlzIntHashNode* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }

    void reserve(unsigned long long nCount)
    {
        sub_0000000140086A40_Rehash(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f));
    }
};

struct Record_140180910
{
    char p00[0x10];
    unsigned char nFlags[4];                // 0x10
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540


inline void UNITS_SetSecondaryFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->secondaryFlags |= dwFlag;
    else
        pUnit->secondaryFlags &= ~dwFlag;
}

__forceinline void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (!pUnit)
        return;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return;
    if (!(pStats->flags & 0x80000000))
        return;
    if (nState < 0 || nState >= 0x1FF)
        return;
    const unsigned int nOld = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (bSet)
        pStats->aBits[nState >> 5] |= g_aMasks[nState & 31];
    else
        pStats->aBits[nState >> 5] &= ~g_aMasks[nState & 31];
    const unsigned int nNew = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (nOld == nNew)
        return;
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    unsigned int* pChanged = &pStats->aBits[(DATATBLS_GetNumStates(nVersion) + 31) / 32];
    pChanged[nState >> 5] |= g_aMasks[nState & 31];
    Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
    if (!pRecord)
        return;
    if (bSet && (pRecord->nFlags[2] & g_aMasks[1]))
        UNITS_SetSecondaryFlag(pUnit, 8, 1);
}

__forceinline void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return;
    STATLIST_ToggleState(pUnit, nState, bSet);
    sub_0000000140262540(pUnit);
}

void sub_00000001403D6C30(unsigned char nVersion, const D2TerrorChangeStrc* pChange, BlzIntHashTable* pMap);   // 0x00000001403D6C30
void sub_00000001403D6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, BlzIntHashTable* pChanges);   // 0x00000001403D6E50
void sub_00000001403D76D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int bChampion, int nMin, int nMax, BlzIntHashTable tBonus);   // 0x00000001403D76D0
// iblis: differs the map is the whole hash map here, with its copy
D2UnitStrc* sub_00000001403D8060(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoords, int nX, int nY, int nMonsterId, int nMode, unsigned short nFlags);   // 0x00000001403D8060
void sub_00000001403E1D50(D2GameStrc* pGame, D2UnitStrc* pUnit, Table_1403E1680* pTable);   // 0x00000001403E1D50
// iblis: differs the unit is the whole unit structure here
void sub_00000001403DAC10(D2UnitStrc* pUnit);   // 0x00000001403DAC10
void sub_00000001403DACD0(D2UnitStrc* pUnit);   // 0x00000001403DACD0
void MONSTERUNIQUE_UMod2_HealthBonus(D2UnitStrc* pUnit, int nTier, int nLife, int nDamage, int nExtra);   // 0x00000001403E1580
// iblis: differs the unit is the whole unit structure here
bool sub_00000001402F48C0(D2ClientStrc* pClient);   // 0x00000001402F48C0
// iblis: differs called with the client here
void sub_00000001402F48B0(D2ClientStrc* pClient, const void* pPacket);   // 0x00000001402F48B0
// iblis: differs called with the client and its packet here
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240

extern void* const g_00000001416469A0[];   // 0x00000001416469A0
struct alignas(16) MinionBonusBind
{
    const int* pTier;                       // 0x00
    const D2HeraldTierStrc* pData;          // 0x08

    MinionBonusBind(const int& nTier, const D2HeraldTierStrc* const& pTier_) : pTier(&nTier), pData(pTier_) {}
};
typedef const MinionBonusBind& BindArg;
struct MinionCallable
{
    void* const* pVTable;                   // 0x00
    char aBind[16]; void* At() { return aBind; } 

    MinionCallable(BindArg tFrom) : pVTable(g_00000001416469A0) { *(MinionBonusBind*)At() = tFrom; }
};
struct MinionFunction
{
    MinionCallable tCallable;               // 0x00
    char p18[0x10];

    MinionFunction(BindArg tFrom) : tCallable(static_cast<BindArg>(tFrom)) {}
};
void sub_00000001402EF4D0(D2UnitStrc* pUnit, MinionFunction* pFunction);   // 0x00000001402EF4D0

#pragma pack(push, 1)
struct D2PacketHerald
{
    unsigned char nHeader;                  // 0x00
    unsigned char nMessage;                 // 0x01
    char p02;
    int nLevelId;                           // 0x03
    char p07[0x1B];
};
#pragma pack(pop)

struct D2ClientStrc
{
    char p000[0x628];
    D2ClientStrc* pListNext;                    // 0x628
};

inline void GAME_SendPacketToAll(D2GameStrc* pGame, const void* pPacket)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
    {
        if (sub_00000001402F48C0(pClient))
            sub_00000001402F48B0(pClient, pPacket);
    }
}

inline int DATATBLS_GetMaxHeraldTier(unsigned char nVersion, int nDifficulty)
{
    Defaults_14027B070* pRecord = sub_000000014027B070(nVersion, nDifficulty);
    if (!pRecord)
        return 0;
    return pRecord->nMaxHeraldTier;
}

inline void TERROR_AddChanges(unsigned char nVersion, D2HeraldTierStrc* pTier, BlzIntHashTable* pChanges)
{
    pChanges->reserve(pTier->tChanges.size());
    for (const D2TerrorChangeStrc& tChange : pTier->tChanges)
        sub_00000001403D6C30(nVersion, &tChange, pChanges);
}

inline void MONSTERUNIQUE_SetStates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pUnused, D2UnitStrc* pUnit)
{
    sub_00000001403DAC10(pUnit);
    sub_00000001403DACD0(pUnit);
}

inline void MONSTERUNIQUE_BoostMinions(D2UnitStrc* pUnit, int nTier, const D2HeraldTierStrc* pTier)
{
    MinionFunction tFunction(MinionBonusBind(nTier, pTier)); 
    sub_00000001402EF4D0(pUnit, &tFunction);
}

inline void AI_SetFlag(D2AiControlStrc* pAiControl, unsigned short nFlag, int bSet)
{
    if (bSet)
        pAiControl->nAiFlags |= nFlag;
    else
        pAiControl->nAiFlags &= ~nFlag;
}

inline void MONSTERUNIQUE_SetAiFlag(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && STATLIST_GetUnitAlignment(pUnit) != 2)
    {
        D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
        if (pAiControl)
            AI_SetFlag(pAiControl, 8, 1);
    }
}

inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }
inline const unsigned long long& Min(const unsigned long long& a, const unsigned long long& b) { return a < b ? a : b; }

inline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->aUMods;
}

inline int MONSTERS_GetLevelId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return pData->nOwnerIndex;
}

inline void UNITS_SetFlag800(D2UnitStrc* pUnit, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= 0x800;
    else
        pUnit->dwFlagEx &= ~0x800;
}

// Counts a new unique monster for its level, and marks the monster as counted.
inline void MONSTERUNIQUE_CountUnique(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    if (!MONSTERS_CheckMonsterFlag(pUnit, 2))
    {
        D2MonsterRegionStrc* pRegion = MONSTERREGION_Get(pGame->pMonReg, MONSTERS_GetLevelId(pUnit));
        if (pRegion && !MONSTERS_CheckTypeFlag(pUnit, 8) && STATLIST_GetUnitAlignment(pUnit) != 2)
            pRegion->nUniques++;
    }
    MONSTERS_SetTypeFlag(pUnit, 8, 1);
}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

// Makes a monster a champion, with one or more bonus properties for the difficulty.
// 0x00000001403E0A90
void sub_00000001403E0A90(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    if (!MONSTERS_GetUMods(pUnit))
        return;
    MONSTERS_SetTypeFlag(pUnit, 1, 1);
    MONSTERUNIQUE_CountUnique(pGame, pUnit);
    const GameInfo_1403DE390 tInfo = SUNIT_GetGameInfo(pGame, pUnit);
    BlzIntHashTable tChanges;
    sub_00000001403D6E50(pGame, pUnit, &tChanges);
    sub_00000001403D76D0(pGame, pUnit, 1, tInfo.nDifficulty + 1, tInfo.nDifficulty + 1, tChanges);
    MONSTERUNIQUE_SetStates(pGame, UNITS_GetRoom(pUnit), nullptr, pUnit);
    UNITS_SetFlag800(pUnit, 1);
    MONSTERS_SetMonsterFlag(pUnit, 8, 1);
}
