// The item in the hand opposite the unit's weapon, when both are equipped, neither is broken or ethereal-flagged, and
// the other is a weapon of type 0x2D; merges the stat lists of both into the unit first. Returns null otherwise.
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x78 - 0x20];
    D2StatListExStrc* pMyLastList;          // 0x78
    char unk0x80[0xE0 - 0x80];
    void* pUnitStats;                       // 0xE0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    D2StatListExStrc* pStatListEx;          // 0x88
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Grid
{
    char pad[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918

int sub_0000000140284320(D2UnitStrc* pUnit);   // 0x0000000140284320
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100
int ITEMS_CheckItemTypeId(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x0000000140254D30

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}


__forceinline bool HasActiveLastList(D2UnitStrc* pItem)
{
    D2StatListExStrc* pStatListEx = pItem->pStatListEx;
    if (!pStatListEx)
        return false;
    D2StatListExStrc* pLast = pStatListEx->pMyLastList;
    return pLast && pLast->dwFlags < 0 && pLast->pUnitStats;
}

__forceinline bool ITEMS_IsDisabled(D2UnitStrc* pItem)
{
    return ITEMS_CheckItemFlag(pItem, 0x100) || ITEMS_CheckItemFlag(pItem, 0x4000);
}

__forceinline D2UnitStrc* GetBodyItem(Inventory* pInventory, int nLoc)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nLoc];
}

// 0x00000001402069A0
D2UnitStrc* sub_00000001402069A0(D2UnitStrc* pUnit)
{
    if (!sub_0000000140284320(pUnit))
        return nullptr;

    Inventory* pInventory = sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return nullptr;

    D2UnitStrc* pItem = sub_0000000140286B70(pInventory);
    if (!pItem)
        return nullptr;

    const unsigned char nBodyLoc = ITEMS_GetBodyLoc(pItem);
    D2UnitStrc* pOther = GetBodyItem(pInventory, nBodyLoc == 4 ? 5 : 4);
    if (!pOther || pOther == pItem)
        return nullptr;

    if (!ITEMS_CheckItemTypeId(pOther, 0x2D))
        return nullptr;

    if (ITEMS_IsDisabled(pItem) || ITEMS_IsDisabled(pOther))
        return nullptr;

    if (HasActiveLastList(pItem))
        STATLIST_MergeStatLists(pUnit, pItem, 0);
    if (HasActiveLastList(pOther))
        STATLIST_MergeStatLists(pUnit, pOther, 1);

    return pOther;
}
