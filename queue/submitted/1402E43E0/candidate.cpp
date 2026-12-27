#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2UnitStrc;

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2GameStrc
{
    char unk0x000[0x104];
    unsigned char nSlot;                    // 0x104 (the difficulty)
    char unk0x105;
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x04];
    StatList* stats;                        // 0x088
    char unk0x090[0xD8 - 0x90];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0x0E0[0x1BD - 0xE0];
    unsigned char nVersion;                 // 0x1BD
};
struct Record14029FB60
{
    char unk0x000[0x18];
    short nMonLvl[3];                       // 0x018
    short nMonLvlEx[3];                     // 0x01E
    char unk0x024[0x18C - 0x24];
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
int sub_00000001402EB4E0(D2GameStrc* pGame, int nLevelId, int nLevel);   // 0x00000001402EB4E0
// iblis: differs the owner it takes is the game, under the name this unit uses

// STATLIST_UnitGetStatValue
inline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, pRecord);
}

// STATLIST_GetUnitBaseStat
inline int GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(pUnit->stats, nStat << 16, pRecord);
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int GetMonsterLevelInArea(int nLevelId, unsigned char nDifficulty, int nVersion)
{
    if (nDifficulty >= 3)
        return 1;
    Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (!pRecord)
        return 1;
    if (nVersion != 1)
        return pRecord->nMonLvlEx[nDifficulty];
    return pRecord->nMonLvl[nDifficulty];
}

// The level a new item gets from the unit that drops it: its own level for a monster or a player, else that of its area.
// 0x00000001402E43E0
int ITEMS_GetItemLevelForNewItem(D2UnitStrc* pUnit, int nLevelId)
{
    if (pUnit)
    {
        if (pUnit->dwUnitType == 1)
        {
            const int nLevel = GetStat(pUnit, 12);
            return nLevel > 1 ? nLevel : 1;
        }
        else if (pUnit->dwUnitType == 0)
        {
            const int nLevel = GetBaseStat(pUnit, 12);
            return nLevel > 1 ? nLevel : 1;
        }
        nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    }
    else if (!nLevelId)
    {
        return 1;
    }
    D2_ASSERT(pUnit);
    D2GameStrc* pGame = pUnit->pUnkD8;
    const int nLevel = sub_00000001402EB4E0(pGame, nLevelId, GetMonsterLevelInArea(nLevelId, pGame->nSlot, pGame->nVersion));
    return nLevel > 1 ? nLevel : 1;
}
