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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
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
    char tMonReg[4];                        // 0x1D0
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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* stats, int nLayerStatId, Record_1400F94C0* pItemStatCost);   // 0x0000000140250F10
void sub_0000000140254410(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403AAEE0
// iblis: differs the same object under the type this unit uses
void UpdateRegion(void* pMonReg, D2UnitStrc* pUnit);   // 0x0000000140334AA0
// iblis: differs the same object under the type this unit uses
struct Record14029FB60
{
    char unk0x00[0x40];
    unsigned char nQuest;                   // 0x40
};
Record14029FB60* sub_000000014029FB60(unsigned char nVersion, int nLevelId);   // 0x000000014029FB60
int sub_0000000140365E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuest);   // 0x0000000140365E40
// iblis: differs the same object under the type this unit uses
void LogQuest(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
extern int questDebug;   // 0x0000000141D70684
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nFlags);   // 0x000000014026CC80
void sub_000000014026BA30(D2UnitStrc* pUnit);   // 0x000000014026BA30
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC4B0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400F94C0* pItemStatCost = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pItemStatCost)
        return 0;
    return sub_0000000140250F10(stats, (nStatId << 16) + nLayer, pItemStatCost);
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

inline void QUESTS_AttachUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = pRoom->data->pLevel->nLevelId;
    if (!nLevelId)
        return;
    const unsigned char nQuest = sub_000000014029FB60(pGame->nItemsTxtVersion, nLevelId)->nQuest;
    if (nQuest && sub_0000000140365E40(pGame, pUnit, nQuest) == 1 && questDebug)
        LogQuest(pGame, "Error attaching to unit", 23, 4);
}

// Brings a unit back to life where it lies: full life, targetable again, and on the collision map.
// 0x0000000140479140
int SKILLS_ResurrectUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    sub_0000000140254410(pUnit, 6, STATLIST_UnitGetStatValue(pUnit, 7, 0), 0);
    UNITS_SetFlagEx(pUnit, 2);
    UNITS_SetFlagEx(pUnit, 4);
    UNITS_SetFlagEx(pUnit, 8);
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        UNITS_SetFlagEx(pUnit, 0x20000);
        UNITS_SetFlagEx(pUnit, 0x4000000);
        sub_00000001403AAEE0(pGame, pUnit, 0);
        UpdateRegion(&pGame->tMonReg, pUnit);
        QUESTS_AttachUnit(pGame, pUnit, pRoom);
        sub_000000014026CC80(UNITS_GetDynamicPath(pUnit), 0x100);
        sub_000000014026BA30(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        COLLISION_SetMaskWithPattern(pRoom, nX, nY, nPattern, 0x100);
    }
    else
    {
        sub_000000014026CC80(UNITS_GetDynamicPath(pUnit), 0x80);
        sub_000000014026BA30(pUnit);
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        COLLISION_SetMaskWithPattern(pRoom, nX, nY, nPattern, 0x80);
    }
    return 1;
}
