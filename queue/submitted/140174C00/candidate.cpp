#include "D2Assert.h"

struct StatList;
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char pad08[0x80];
    StatList* stats;                        // 0x88
    char pad90[0x12D];
    unsigned char version;                  // 0x1BD
};
struct Record_1400F94C0;
struct Record_14025BCE0
{
    char pad00[0x142];
    unsigned char nQuest;                   // 0x142
};
struct StatRecord;

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int ITEMS_GetItemType(Unit* pItem);   // 0x000000014026E6D0
int ITEMS_IsRepairable(Unit* pItem);   // 0x000000014026E220
int ITEMS_HasDurability(Unit* pItem);   // 0x0000000140272840
int sub_0000000140256330(Unit* pUnit);   // 0x0000000140256330
int sub_00000001402726B0(Unit* pItem);   // 0x00000001402726B0
int sub_0000000140275FF0(Unit* pItem, int* pbCharged);   // 0x0000000140275FF0

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, (StatRecord*)pRecord);
}

inline bool IsStackable(Unit* pItem)
{
    if (!pItem || pItem->type != 4)
        return false;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->version, pItem->classId);
    D2_ASSERT(pRecord);
    return pRecord->nQuest != 0;
}

// NPCMENU_ItemNeedsRepair (Iblis-Codex 0x004B1F80, Source/D2Client/UI/npcmenu.cpp).
// 0x0000000140174C00
bool sub_0000000140174C00(Unit* pItem)
{
    if (ITEMS_GetItemType(pItem) == 4)
        return false;
    if (!ITEMS_IsRepairable(pItem))
        return false;
    if (ITEMS_HasDurability(pItem))
    {
        const int nMax = sub_0000000140256330(pItem);
        if (nMax && GetStat(pItem, 72) < nMax)
            return true;
    }
    if (IsStackable(pItem) && GetStat(pItem, 70) < sub_00000001402726B0(pItem))
        return true;
    int bCharged;
    return sub_0000000140275FF0(pItem, &bCharged) && !bCharged;
}
