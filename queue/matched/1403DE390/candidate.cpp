#include "D2Assert.h"

struct D2UnitStrc;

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
    char p10C[0x64];
    unsigned int dwGameFrame;               // 0x170
};

struct D2AiControlStrc
{
    char p000[0x60];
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
    int n0C;
    int n10;
    int n14;
    int n18;
    int n1C;
    int n20;
    int n24;
    int n28;
    int n2C;
    int n30;
    int n34;
};

struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x14];
    D2AiControlStrc* pAiControl;            // 0x030
    char p038[0x38];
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

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nFlagCount;                         // 0x298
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

inline int DATATBLS_GetNumStates(unsigned char nVersion)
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

struct Record14029FB60
{
    char p000[0x18];
    short nMonLvl[3];                       // 0x018
    short nMonLvlEx[3];                     // 0x01E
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
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
struct Owner_1402EECC0;
int sub_00000001402EB4E0(Owner_1402EECC0* pOwner, int nSlot, int nLevel);   // 0x00000001402EB4E0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int LEVELS_GetMonsterLevel(unsigned char nVersion, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    if (nDifficulty >= 3)
        return 1;
    Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (!pRecord)
        return 1;
    if (bExpansion)
        return pRecord->nMonLvlEx[nDifficulty];
    return pRecord->nMonLvl[nDifficulty];
}

inline int GAME_GetMonsterLevel(D2GameStrc* pGame, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    const int nLevel = LEVELS_GetMonsterLevel(pGame->nItemsTxtVersion, nLevelId, nDifficulty, bExpansion);
    return sub_00000001402EB4E0(reinterpret_cast<Owner_1402EECC0*>(pGame), nLevelId, nLevel);
}

inline void STATLIST_SetListStat(unsigned char nVersion, StatList* pList, int nStat, int nValue, unsigned short nLayer)
{
    if (!pList)
        return;
    STATLIST_SetStatValue(nVersion, pList, nStat, nValue, nLayer);
}

inline const int& D2_Min(const int& a, const int& b)
{
    return a < b ? a : b;
}

// Sets the level, the attack rating and the elemental damage of the towers and other summons 326 to 330 and 369.
// 0x00000001403DE390
void sub_00000001403DE390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, int nUnused2)
{
    int nLevel = 2;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    if (nLevelId)
    {
        const GameInfo_1403DE390 tInfo = SUNIT_GetGameInfo(pGame, pUnit);
        const GameInfo_1403DE390& rInfo = tInfo;
        nLevel = GAME_GetMonsterLevel(pGame, nLevelId, rInfo.nDifficulty, rInfo.nVersion != 1);
        nLevel = nLevel > 1 ? nLevel : 1;
    }

    const int nResist = D2_Min(nLevel + 50, 90);
    STATLIST_SetUnitStat(pUnit, 12, nLevel, 0);
    STATLIST_SetUnitStat(pUnit, 19, nResist, 0);
    D2_ASSERT(UNITS_GetUnitType(pUnit) == 1);
    StatList* pList = STATLIST_GetUnitList(pUnit, 1);
    switch (static_cast<unsigned int>(UNITS_GetClassId(pUnit)))
    {
    case 326:
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 21, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 22, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 48, nLevel >> 1, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 49, (3 * nLevel) >> 1, 0);
        break;
    case 327:
    case 328:
    {
        const int nMinimum = D2_Min(nLevel, (nLevel >> 1) + 1);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 21, nMinimum, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 22, nLevel, 0);
        break;
    }
    case 329:
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 21, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 22, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 57, nLevel, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 58, nLevel << 1, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 59, nLevel << 1, 0);
        break;
    case 330:
    case 369:
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 21, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 22, 0, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 50, nLevel >> 1, 0);
        STATLIST_SetListStat(pGame->nItemsTxtVersion, pList, 51, (3 * nLevel) >> 1, 0);
        break;
    }
}
