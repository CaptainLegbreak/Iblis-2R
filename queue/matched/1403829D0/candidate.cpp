#include "D2Assert.h"

// Reports a player's stats 79, 80 and 85 again for each that the given stat list holds (the stat list's value is
// only tested; the player's own base value is what is reported).

struct StatList;
struct StatRecord;

struct Unit
{
    int type;                   // 0x00
    char pad04[0x88 - 0x04];
    StatList* stats;            // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;   // 0x1BD
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_00000001402F1020(Unit*, int, int, Unit*, unsigned short);   // 0x00000001402F1020
// iblis: differs its definition takes the stat as unsigned short, but this caller passes the full int with no zero-extension

__forceinline int STATLIST_GetUnitBaseStat(Unit* pUnit, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    return BaseStat(pStatList, nStat << 16, pRecord);
}

__forceinline int STATLIST_HasBaseStat(unsigned char nVersion, StatList* pStatList, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    return pRecord && BaseStat(pStatList, nStat << 16, pRecord);
}

__forceinline void ResendStat(unsigned char nVersion, Unit* pPlayer, StatList* pStatList, int nStat)
{
    if (STATLIST_HasBaseStat(nVersion, pStatList, nStat))
    {
        sub_00000001402F1020(pPlayer, nStat, STATLIST_GetUnitBaseStat(pPlayer, nStat), pPlayer, 0);
    }
}

// 0x00000001403829D0
void sub_00000001403829D0(unsigned char nVersion, Unit* pPlayer, void* pUnused, StatList* pStatList)
{
    D2_ASSERT(pPlayer && pPlayer->type == 0);
    if (!pStatList)
    {
        return;
    }

    ResendStat(nVersion, pPlayer, pStatList, 79);
    ResendStat(nVersion, pPlayer, pStatList, 80);
    ResendStat(nVersion, pPlayer, pStatList, 85);
}
