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
    char p000[0x2CC];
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
    char p01C[0x14];
    D2AiControlStrc* pAiControl;            // 0x030
    char p038[0x28];
    void* pRoomCoordList;                   // 0x060
    char p068[0x8];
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

struct D2ClientStrc
{
    char p000[0x278];
    D2UnitStrc* pPlayer;                    // 0x278
};

struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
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
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2PlayerDataStrc* pPlayerData;
    };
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

struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char p08[0x10];
    D2DrlgRoomStrc* data;                   // 0x18
    char p20[0x20];
    unsigned int nNumRooms;                 // 0x40
};

struct Inventory
{
    unsigned int signature;                 // 0x00
    char p04[0x3C];
    D2UnitStrc* cursor;                     // 0x40
};

int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs called with this source file's own structures

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline bool DUNGEON_AreRoomsNear(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc* pOther)
{
    if (pRoom == pOther)
        return true;
    D2ActiveRoomStrc** pEnd = &pRoom->ppRoomList[pRoom->nNumRooms];
    for (D2ActiveRoomStrc** p = pRoom->ppRoomList; p != pEnd; ++p)
    {
        if (*p == pOther)
            return true;
    } 
    return false;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline D2UnitStrc* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->cursor;
}

inline bool PLRTRADE_IsActive(D2UnitStrc* pUnit)
{
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    return pClient && pClient->pPlayer == pUnit;
}

// Says whether two players may trade: both alive, close together in a town, and with nothing in their hands.
// 0x00000001403C54E0
bool sub_00000001403C54E0(D2UnitStrc* pFirst, D2UnitStrc* pSecond)
{
    if (!pFirst || !pSecond || pFirst == pSecond)
        return false;
    if (UNITS_IsDead(pFirst) || UNITS_IsDead(pSecond))
        return false;
    if (!PLRTRADE_IsActive(pFirst) || !PLRTRADE_IsActive(pSecond))
        return false;
    if (!UNITS_CheckFlag(pFirst, 2) || !UNITS_CheckFlag(pSecond, 2))
        return false;
    if (STATES_CheckState(pFirst, 0x36) || STATES_CheckState(pSecond, 0x36))
        return false;
    if ((unsigned int)sub_00000001402817F0(pFirst, pSecond) > 50)
        return false;
    if (UNITS_TestCollisionBetweenInteractingUnits(pFirst, pSecond, 0x804))
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pFirst);
    if (!pRoom || !DUNGEON_IsRoomInTown(pRoom))
        return false;
    D2ActiveRoomStrc* pOther = UNITS_GetRoom(pSecond);
    if (!pOther || !DUNGEON_IsRoomInTown(pOther))
        return false;
    if (!DUNGEON_AreRoomsNear(pRoom, pOther))
        return false;
    if (INVENTORY_GetCursorItem(sub_0000000140236970(pFirst)))
        return false;
    if (INVENTORY_GetCursorItem(sub_0000000140236970(pSecond)))
        return false;
    return true;
}
