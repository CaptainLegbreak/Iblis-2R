struct StatList;
struct StatRecord;
struct Unit;

// The item's place in its inventory list.
struct ItemExtra_140383D30
{
    char aUnk00[0x10];
    Unit* pNext;                            // 0x10
    char aUnk18[1];
    unsigned char nNodePos;                 // 0x19
};

struct ItemData_140383D30
{
    char aUnk00[0x18];
    unsigned int dwFlags;                   // 0x18
    char aUnk1C[0xA0 - 0x1C];
    ItemExtra_140383D30 tExtra;             // 0xA0
};

struct Unit
{
    int nType;                              // 0x00
    char aUnk04[0x0C];
    ItemData_140383D30* pItemData;          // 0x10
    char aUnk18[0x88 - 0x18];
    StatList* pStats;                       // 0x88
    char aUnk90[0x1BD - 0x90];
    unsigned char nTableIndex;              // 0x1BD
};

struct Inventory_140383D30
{
    unsigned int dwSignature;               // 0x00
    char aUnk04[0x0C];
    Unit* pFirstItem;                       // 0x10
};

struct Game_140383D30;
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
int sub_0000000140273980(Unit* pItem, int nType);   // 0x0000000140273980
int sub_0000000140272840(Unit* unit);   // 0x0000000140272840
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x0000000140250F10
void sub_000000014027F320(Unit* pUnit, int nValue);   // 0x000000014027F320
void sub_000000014031E090(Game_140383D30* pGame, Unit* pUnit, Unit* pItem);   // 0x000000014031E090

inline ItemExtra_140383D30* GetExtra_140383D30(Unit* pItem)
{
    if (pItem->nType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}

inline int GetStat_140383D30(Unit* pUnit, int nStat)
{
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nTableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}

inline int CheckItemFlag_140383D30(Unit* pItem, unsigned int dwFlag)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwFlags & dwFlag;
}

inline bool IsSpent_140383D30(Unit* pItem)
{
    if (!pItem)
        return false;
    return GetStat_140383D30(pItem, 0x48) > 0 || CheckItemFlag_140383D30(pItem, 0x100);
}

// Uses up every belt item of type 0x2D that passes the check: the first time marks the player, then hands each item to
// 0x14031E090 and restarts from the inventory's first item, since that may change the list.
// 0x0000000140383D30
void sub_0000000140383D30(Game_140383D30* pGame, Unit* pUnit)
{
    if (!pUnit || pUnit->nType != 0)
        return;
    Inventory_140383D30* pInventory = (Inventory_140383D30*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    int bStarted = 0;
    for (Unit* pItem = pInventory->pFirstItem; pItem;)
    {
        ItemExtra_140383D30* pExtra = GetExtra_140383D30(pItem);
        if (!pExtra || pExtra->nNodePos != 3 || !sub_0000000140273980(pItem, 0x2D) || !sub_0000000140272840(pItem)
            || IsSpent_140383D30(pItem))
        {
            pExtra = GetExtra_140383D30(pItem);
            pItem = pExtra ? pExtra->pNext : nullptr;
            continue;
        }
        if (!bStarted)
        {
            sub_000000014027F320(pUnit, 1);
            bStarted = 1;
        }
        sub_000000014031E090(pGame, pUnit, pItem);
        if (pInventory->dwSignature != 0x1020304)
            return;
        pItem = pInventory->pFirstItem;
    }
}
