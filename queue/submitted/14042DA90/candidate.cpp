// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct StatList;
struct D2MonsterDataStrc
{
    char unk0x00[0x6C];
    int nOwnerIndex;                            // 0x6C
    unsigned short wSummonerFlag;           // 0x70
};
struct D2MonRegStrc
{
    char unk0x00[0x2D0];
    int nMonstersKilled;                    // 0x2D0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0x48];
    StatList* stats;          // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;         // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0xC9];
    D2MonRegStrc* pMonReg[1];                        // 0x1D0
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* stats, int nLayerStatId, Record_1400DD5D0* pItemStatCost);   // 0x000000014020BB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void sub_000000014035F140(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014035F140
// iblis: differs the same object under the type this unit uses
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
// iblis: differs the same object under the type this unit uses
struct Record14029FB60
{
    char unk0x00[0x38];
    unsigned char nQuest;                   // 0x38
};
Record14029FB60* sub_0000000140257E10(unsigned char nVersion, int nLevelId);   // 0x0000000140257E10
int sub_000000014031A9D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuest);   // 0x000000014031A9D0
// iblis: differs the same object under the type this unit uses
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the same objects under the type names this unit uses
void PATH_SetFootprintCollisionMask(D2DynamicPathStrc* pPath, int nFlags);   // 0x0000000140225D80
void sub_0000000140224BB0(D2UnitStrc* pUnit);   // 0x0000000140224BB0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140226030
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140264740

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400DD5D0* pItemStatCost = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pItemStatCost)
        return 0;
    return sub_000000014020BB70(stats, (nStatId << 16) + nLayer, pItemStatCost);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->dwUnitType;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2MonsterDataStrc* UnitGetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline int MonsterTestSummonerFlag(D2UnitStrc* pMonster, unsigned short wFlag)
{
    D2MonsterDataStrc* pMonsterData = UnitGetMonsterData(pMonster);
    if (!pMonsterData)
        return 0;
    if (pMonsterData->wSummonerFlag & wFlag)
        return 1;
    return 0;
}

inline int MONSTERS_GetRegion(D2UnitStrc* pMonster)
{
    D2MonsterDataStrc* pMonsterData = UnitGetMonsterData(pMonster);
    return pMonsterData ? pMonsterData->nOwnerIndex : 0;
}

inline void MONSTERREGION_UndoMonsterKill(D2MonRegStrc** ppMonReg, D2UnitStrc* pUnit)
{
    if (MonsterTestSummonerFlag(pUnit, 2))
        return;
    D2MonRegStrc* pMonReg = ppMonReg[MONSTERS_GetRegion(pUnit)];
    if (!STATLIST_GetUnitAlignment(pUnit))
        --pMonReg->nMonstersKilled;
}

inline void QUESTS_AttachUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = pRoom->data->pLevel->nLevelId;
    if (!nLevelId)
        return;
    const unsigned char nQuest = sub_0000000140257E10(pGame->nItemsTxtVersion, nLevelId)->nQuest;
    if (nQuest && sub_000000014031A9D0(pGame, pUnit, nQuest) == 1)
        QUESTS_StateDebug(pGame, "Error attaching to unit");
}

// Brings a unit back to life where it lies: full life, targetable again, and on the collision map.
// 0x000000014042DA90
int SKILLS_ResurrectUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    STATLIST_SetUnitStat(pUnit, 6, STATLIST_UnitGetStatValue(pUnit, 7, 0), 0);
    UNITS_SetFlagEx(pUnit, 2);
    UNITS_SetFlagEx(pUnit, 4);
    UNITS_SetFlagEx(pUnit, 8);
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        UNITS_SetFlagEx(pUnit, 0x20000);
        UNITS_SetFlagEx(pUnit, 0x4000000);
        sub_000000014035F140(pGame, pUnit, 0);
        MONSTERREGION_UndoMonsterKill(pGame->pMonReg, pUnit);
        QUESTS_AttachUnit(pGame, pUnit, pRoom);
        PATH_SetFootprintCollisionMask(UNITS_GetDynamicPath(pUnit), 0x100);
        sub_0000000140224BB0(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        COLLISION_SetMaskWithPattern(pRoom, nX, nY, nPattern, 0x100);
    }
    else
    {
        PATH_SetFootprintCollisionMask(UNITS_GetDynamicPath(pUnit), 0x80);
        sub_0000000140224BB0(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        COLLISION_SetMaskWithPattern(pRoom, nX, nY, nPattern, 0x80);
    }
    return 1;
}
