#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned char nFlags38;                 // 0x38
    char unk0x39[0xB];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xCC4];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline bool DUNGEON_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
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

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return false;
    if (pStatList->dwFlags >= 0)
        return false;
    const unsigned int nBits = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30)[nState >> 5];
    return (nBits & (1u << (nState & 31))) != 0;
}

inline bool SUNIT_IsAlive(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwFlagEx & 0x10000)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return false;
        return true;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return false;
        return true;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int SEED_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
}

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x18];
    unsigned int nTargetDistance;           // 0x20
};
struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
    char unk0x34[0x8];
    unsigned char nFlags3C;                 // 0x3C
};
struct Registry_14028B4C0;
struct StatIncrease
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nAmount;                            // 0x0C
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0
void STATLIST_AddStat(unsigned char nVersion, StatList* pStatList, int nStat, int nAmount, unsigned short nLayer);   // 0x0000000140254130
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
Registry_14028B4C0* Events();   // 0x000000014028B4C0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
struct D2RoomStrc_1402E72C0;
struct D2LogicalSubsetStrc;
D2LogicalSubsetStrc* sub_00000001402E72C0(D2RoomStrc_1402E72C0* pDrlgRoom, int nX, int nY);   // 0x00000001402E72C0
int sub_000000014035FAB0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pTile, int nMonsterId, int* pX, int* pY, int nFlags);   // 0x000000014035FAB0
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430

inline void STATLIST_AddUnitStat(D2UnitStrc* pUnit, int nStat, int nAmount, unsigned short nLayer)
{
    if (!nAmount)
        return;
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->nItemsTxtVersion, reinterpret_cast<StatList*>(pUnit->stats), nStat, nAmount, nLayer);
    if (nAmount > 0)
    {
        StatIncrease tEvent = { pUnit, nStat, nAmount };
        Notify(reinterpret_cast<char*>(Events()) + 0x5C8, &tEvent);
    }
}

inline short MONSTERS_GetBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nInvalid = -1;
    if (pUnit->dwUnitType == 1)
    {
        int nId = pUnit->dwClassId;
        Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(pUnit->nItemsTxtVersion, nId);
        if (pMonStatsTxt)
            nId = pMonStatsTxt->nBaseId;
        const int nVersion = pGame->nItemsTxtVersion;
        if (nId < 0 || nId >= DATATBLS_GetDataTables(static_cast<unsigned char>(nVersion))->nMonStatsTxtRecordCount)
            return nInvalid;
        return nId;
    }
    return nInvalid;
}

// Now and then a hurt or idle monster gets away: it digs to a free place of its room near by, and when badly hurt sometimes regains some life first.
// 0x0000000140441E50
int sub_0000000140441E50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!SUNIT_IsAlive(pUnit) || !(pAiTickParam->pAiControl->nFlags38 & 0x20))
        return 0;
    if (SEED_RollPercentage(pUnit) >= 40)
        return 0;
    const short nBaseId = MONSTERS_GetBaseId(pGame, pUnit);
    Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(pGame->nItemsTxtVersion, pUnit->dwClassId);
    int bRanged = !pMonStatsTxt ? 0 : pMonStatsTxt->nFlags3C & 2;
    const int nMonsterId = nBaseId;
    if (nBaseId == 10 || nBaseId == 345 || nBaseId == 557)
        bRanged = 1;
    const int nLifePercent = sub_0000000140281450(pUnit);
    if (nLifePercent >= 30 && (bRanged || pAiTickParam->nTargetDistance >= 10))
        return 0;
    if (SEED_RollPercentage(pUnit) >= 15)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int nX;
    int nY;
    void* pTile = sub_00000001402E72C0(reinterpret_cast<D2RoomStrc_1402E72C0*>(pRoom->data), UNITS_GetXPosition(pUnit) / 5, UNITS_GetYPosition(pUnit) / 5);
    if (!sub_000000014035FAB0(pGame, pRoom, pTile, nMonsterId, &nX, &nY, 0))
        return 0;
    const int nTargetY = nY;
    const int nTargetX = nX;
    D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nTargetX, nTargetY);
    if (!pTargetRoom || DUNGEON_IsTownLevel(pTargetRoom->data->pLevel->nLevelId))
        return 0;
    if (nLifePercent < 30 && SEED_RollPercentage(pUnit) < 25 && !STATES_CheckState(pUnit, 52))
    {
        int nHeal = STATLIST_UnitGetStatValue(pUnit, 12, 0) << 8;
        const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
        const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
        if (nLife + nHeal > nMaxLife)
            nHeal = nMaxLife - nLife;
        STATLIST_AddUnitStat(pUnit, 6, nHeal, 0);
    }
    UseSkill(pGame, pUnit, 4, 184, nullptr, nTargetX, nTargetY, 0);
    return 1;
}
