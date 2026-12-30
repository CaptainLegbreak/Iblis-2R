#include "D2Assert.h"
#include <string.h>
struct StatList;
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nTables, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                  // 0x008
    char pad00C[0x7C];
    StatList* stats;                       // 0x088
    char pad090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc;
int PLAYER_DropGold(D2GameStrc* pGame, Unit* pUnit, int nUnitId, int nGold);   // 0x00000001402C6F90
#pragma pack(push, 1)
struct Command_140307DC0
{
    unsigned char nCommand;                 // 0x00
    unsigned int nHeld;                     // 0x01
    unsigned int nGold;                     // 0x05
};
#pragma pack(pop)

inline int GetStat_140307DC0(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(stats, nStat << 16, pRecord);
}
inline int GetUnitId(Unit* pUnit) { return pUnit ? pUnit->id : -1; }

// A player drops gold: 1 when the amount does not fit what the client believes to hold or the player holds.
// 0x0000000140307DC0
int sub_0000000140307DC0(D2GameStrc* pGame, Unit* pPlayer, const void* pData, int nLength)
{
    D2_ASSERT(nLength == sizeof(Command_140307DC0));
    Command_140307DC0 tCommand;
    memcpy(&tCommand, pData, nLength);
    if (GetStat_140307DC0(pPlayer, 14) != tCommand.nHeld)
        return 1;
    if (tCommand.nGold > tCommand.nHeld || tCommand.nGold > 0x7FFFFFFF || tCommand.nGold == 0)
        return 1;
    D2_ASSERT(GetStat_140307DC0(pPlayer, 14) >= 0);
    const int bDropped = PLAYER_DropGold(pGame, pPlayer, GetUnitId(pPlayer), tCommand.nGold);
    D2_ASSERT(bDropped);
    return 0;
}
