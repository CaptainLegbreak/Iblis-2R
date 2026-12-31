// SKILLDESC_SwitchToFirstWeapon
// Dual wielding: takes the stats of the weapon in the other hand off the unit and puts the first one's back on. Follows the
// Debug build's 0x140851B90.
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    int dwItemFlags;                        // 0x18
    char unk0x1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x78 - 0x20];
    D2StatListExStrc* pMyLastList;            // 0x78
    char unk0x80[0xA0 - 0x80];
    void* pStatsFull;                       // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x88 - 0x18];
    D2StatListExStrc* stats;            // 0x88
};
struct GridInfo;
struct Grid;
struct Info;
struct Inventory;
struct UNIT;
struct Unit;
extern GridInfo g_GridInfo;                 // 0x00000001418A6950
struct Grid_1401C3D70
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nGrid, const Info* pInfo);   // 0x000000014023E110
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
int ITEMSIsA(UNIT* hItem, int nArg2);   // 0x000000014022CD00
int sub_000000014023D330(UNIT* pUnit);   // 0x000000014023D330
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x000000014020EEF0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->dwItemFlags & nFlag;
}

inline int ITEMS_IsUsable(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);

}

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->nBodyLoc;
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(void* pInventory, int nBodyLoc)
{
    if (!pInventory)
        return nullptr;
    if (*static_cast<int*>(pInventory) != 0x1020304)
        return nullptr;
    Grid_1401C3D70* pGrid = reinterpret_cast<Grid_1401C3D70*>(INVENTORY_GetGrid(static_cast<Inventory*>(pInventory), 0, reinterpret_cast<const Info*>(&g_GridInfo)));
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

// 0x00000001401C3D70
D2UnitStrc* SKILLDESC_SwitchToFirstWeapon(D2UnitStrc* pUnit)
{
    if (!sub_000000014023D330(reinterpret_cast<UNIT*>(pUnit)))
        return nullptr;
    void* pInventory = sub_0000000140236970(reinterpret_cast<Unit*>(pUnit));
    if (!pInventory)
        return nullptr;
    D2UnitStrc* pWeapon = reinterpret_cast<D2UnitStrc*>(sub_000000014023FBB0(static_cast<Inventory*>(pInventory)));
    if (!pWeapon)
        return nullptr;
    const int nBodyLoc = ITEMS_GetBodyLocation(pWeapon);
    D2UnitStrc* pOther = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc == 4 ? 5 : 4);
    if (!pOther || pOther == pWeapon)
    {
        if (pWeapon && ITEMS_IsUsable(pWeapon))
            STATLIST_MergeStatLists(pUnit, pWeapon, 1);
        return pWeapon;
    }
    if (!ITEMSIsA(reinterpret_cast<UNIT*>(pOther), 45))
    {
        if (pWeapon && ITEMS_IsUsable(pWeapon))
            STATLIST_MergeStatLists(pUnit, pWeapon, 1);
        return pWeapon;
    }
    if (!ITEMS_IsUsable(pWeapon) || !ITEMS_IsUsable(pOther))
    {
        if (pWeapon && ITEMS_IsUsable(pWeapon))
            STATLIST_MergeStatLists(pUnit, pWeapon, 1);
        return pWeapon;
    }
    if (pOther)
        STATLIST_MergeStatLists(pUnit, pOther, 0);
    if (pWeapon)
        STATLIST_MergeStatLists(pUnit, pWeapon, 1);
    return pWeapon;
}
