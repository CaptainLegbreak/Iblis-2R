#include "D2Assert.h"
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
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
int ITEMS_GetFileIndex(Unit* pItem);   // 0x0000000140273B40
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nStat, StatRecord* pRecord);   // 0x0000000140250F10

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, (StatRecord*)pRecord);
}
void sub_0000000140254130(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event, a bool in other callers

// Uses an item that adds its stat 71 to the stat its file index names: adds it to the player and announces an increase.
// 0x00000001403C6080
bool sub_00000001403C6080(D2GameStrc* pGame, Unit* pPlayer, Unit* pItem)
{
    int nStat = ITEMS_GetFileIndex(pItem);
    if (!sub_00000001400F94C0(pGame->nItemsTxtVersion, nStat))
        return false;
    int nValue = GetStat(pItem, 71);
    if (!nValue)
        return false;
    D2_ASSERT(pPlayer);
    sub_0000000140254130(pPlayer->tableIndex, pPlayer->stats, nStat, nValue, 0);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pPlayer, nStat, nValue };
        sub_00000001400780C0((char*)sub_000000014028B4C0() + 0x5C8, &tEvent);
    }
    return true;
}
