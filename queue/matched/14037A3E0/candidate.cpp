#include "D2Assert.h"
struct StatList;
struct StatRecord;
struct Record_1400DD5D0;
struct Unit
{
    unsigned char aUnk000[0x88];
    StatList* stats;                        // 0x088
    unsigned char aUnk090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
struct D2StatChangeEventStrc
{
    Unit* pUnit;                            // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};
struct D2GameStrc
{
    unsigned char aUnk000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
int ITEMS_GetFileIndex(Unit* pItem);   // 0x000000014022CEE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nStat, StatRecord* pRecord);   // 0x000000014020BB70

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, (StatRecord*)pRecord);
}
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x000000014006E4A0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event, a bool in other callers

// Uses an item that adds its stat 71 to the stat its file index names: adds it to the player and announces an increase.
// 0x000000014037A3E0
bool sub_000000014037A3E0(D2GameStrc* pGame, Unit* pPlayer, Unit* pItem)
{
    int nStat = ITEMS_GetFileIndex(pItem);
    if (!sub_00000001400DD5D0(pGame->nItemsTxtVersion, nStat))
        return false;
    int nValue = GetStat(pItem, 71);
    if (!nValue)
        return false;
    D2_ASSERT(pPlayer);
    STATLIST_AddStat(pPlayer->tableIndex, pPlayer->stats, nStat, nValue, 0);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pPlayer, nStat, nValue };
        sub_000000014006E4A0((char*)sub_0000000140244490() + 0x5C8, &tEvent);
    }
    return true;
}
