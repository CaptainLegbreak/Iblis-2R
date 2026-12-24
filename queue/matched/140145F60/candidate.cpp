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
struct Record_1400DD5D0;
struct Record_140214DE0
{
    char pad00[0x142];
    unsigned char nQuest;                   // 0x142
};
struct StatRecord;

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int ITEMS_GetItemType(Unit* pItem);   // 0x0000000140227820
int ITEMS_IsRepairable(Unit* pItem);   // 0x0000000140227300
int ITEMS_HasDurability(Unit* pItem);   // 0x000000014022BB30
int sub_000000014020FB70(Unit* pUnit);   // 0x000000014020FB70
int sub_000000014022B9A0(Unit* pItem);   // 0x000000014022B9A0
int sub_000000014022F320(Unit* pItem, int* pbCharged);   // 0x000000014022F320

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, (StatRecord*)pRecord);
}

inline bool IsStackable(Unit* pItem)
{
    if (!pItem || pItem->type != 4)
        return false;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->version, pItem->classId);
    D2_ASSERT(pRecord);
    return pRecord->nQuest != 0;
}

// NPCMENU_ItemNeedsRepair (Iblis-Codex 0x004B1F80, Source/D2Client/UI/npcmenu.cpp).
// 0x0000000140145F60
bool sub_0000000140145F60(Unit* pItem)
{
    if (ITEMS_GetItemType(pItem) == 4)
        return false;
    if (!ITEMS_IsRepairable(pItem))
        return false;
    if (ITEMS_HasDurability(pItem))
    {
        const int nMax = sub_000000014020FB70(pItem);
        if (nMax && GetStat(pItem, 72) < nMax)
            return true;
    }
    if (IsStackable(pItem) && GetStat(pItem, 70) < sub_000000014022B9A0(pItem))
        return true;
    int bCharged;
    return sub_000000014022F320(pItem, &bCharged) && !bCharged;
}
