#include <iso646.h>
struct StatList;
struct StatRecord;
struct Unit;

// The item's place in its inventory list.
struct ItemExtra_1403384C0
{
    char aUnk00[0x10];
    Unit* pNext;                            // 0x10
    char aUnk18[1];
    unsigned char nNodePos;                 // 0x19
};

struct ItemData_1403384C0
{
    char aUnk00[0x18];
    unsigned int dwFlags;                   // 0x18
    char aUnk1C[0xA0 - 0x1C];
    ItemExtra_1403384C0 tExtra;             // 0xA0
};

struct Unit
{
    int nType;                              // 0x00
    char aUnk04[0x0C];
    ItemData_1403384C0* pItemData;          // 0x10
    char aUnk18[0x88 - 0x18];
    StatList* pStats;                       // 0x88
    char aUnk90[0x1BD - 0x90];
    unsigned char nTableIndex;              // 0x1BD
};

struct Inventory_1403384C0
{
    unsigned int dwSignature;               // 0x00
    char aUnk04[0x0C];
    Unit* pFirstItem;                       // 0x10
};

struct Game_1403384C0;
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
int sub_000000014022CD00(Unit* pItem, int nType);   // 0x000000014022CD00
int sub_000000014022BB30(Unit* unit);   // 0x000000014022BB30
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x000000014020BB70
void sub_0000000140238380(Unit* pUnit, int nValue);   // 0x0000000140238380
void sub_00000001402D45A0(Game_1403384C0* pGame, Unit* pUnit, Unit* pItem);   // 0x00000001402D45A0

inline ItemExtra_1403384C0* GetExtra_1403384C0(Unit* pItem)
{
    if (pItem->nType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}

inline int GetStat_1403384C0(Unit* pUnit, int nStat)
{
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nTableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, pRecord);
}

inline int CheckItemFlag_1403384C0(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwFlags & dwFlag;
}

struct Holder { Unit* p; Holder(Unit* q) : p(q) {} operator Unit*() const { return p; } };
inline bool IsSpent_1403384C0(Unit* pItem)
{
     
    if ((long long)pItem <= 0)
        return false;
    return GetStat_1403384C0(pItem, 0x48) > 0 || CheckItemFlag_1403384C0(pItem, 0x100);
}

// Uses up every belt item of type 0x2D that passes the check: the first time marks the player, then hands each item to
// 0x1402D45A0 and restarts from the inventory's first item, since that may change the list.
// 0x00000001403384C0
void sub_00000001403384C0(Game_1403384C0* pGame, Unit* pUnit)
{
    if (!pUnit || pUnit->nType != 0)
        return;
    Inventory_1403384C0* pInventory = (Inventory_1403384C0*)sub_0000000140236970((Unit_140236970*)pUnit);
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    int bStarted = 0;
    for (Unit* pItem = pInventory->pFirstItem; pItem;)
    {
        for (int nOnce = 1; nOnce; --nOnce) { } ItemExtra_1403384C0* pExtra = GetExtra_1403384C0(pItem);
        if (!pExtra || pExtra->nNodePos != 3 || !sub_000000014022CD00(pItem, 0x2D) || !sub_000000014022BB30(pItem)
            || IsSpent_1403384C0(pItem))
        {
            pExtra = GetExtra_1403384C0(pItem);
            pItem = pExtra ? pExtra->pNext : nullptr;
            continue;
        }
        for (int nOnce = 1; nOnce; --nOnce) { } if (!bStarted)
        {
            sub_0000000140238380(pUnit, 1);
            bStarted = 1;
        }
        sub_00000001402D45A0(pGame, pUnit, pItem);
        if (pInventory->dwSignature != 0x1020304)
            return;
        pItem = pInventory->pFirstItem;
    }
}
