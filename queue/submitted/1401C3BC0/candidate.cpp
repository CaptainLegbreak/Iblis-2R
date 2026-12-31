// SKILLDESC_SwitchToOtherWeapon
// Dual wielding: takes the first weapon's stats off the unit, puts those of the one in the other hand on and gives that one
// back. Follows the Debug build's 0x140851A30.
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    int dwItemFlags;                        // 0x18
    char unk0x1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x78 - 0x20];
    D2StatListStrc* pParent;                // 0x78
    char unk0x80[0xA0 - 0x80];
    void* pOwner;                           // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;            // 0x88
};
struct GridInfo;
struct Grid;
struct Info;
struct Inventory;
struct UNIT;
struct Unit;
extern GridInfo g_GridInfo;                 // 0x00000001418A6950
struct Grid_1401C3BC0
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
    Grid_1401C3BC0* pGrid = reinterpret_cast<Grid_1401C3BC0*>(INVENTORY_GetGrid(static_cast<Inventory*>(pInventory), 0, reinterpret_cast<const Info*>(&g_GridInfo)));
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

inline void* STATLIST_GetOwner(D2UnitStrc* pUnit, int* pActive)
{
    if (!pUnit)
    {
        if (pActive)
            *pActive = 0;
        return nullptr;
    }
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        if (pActive)
            *pActive = 0;
        return nullptr;
    }
    if (!pStatList->pParent)
    {
        if (pActive)
            *pActive = 0;
        return nullptr;
    }
    if (!(pStatList->pParent->dwFlags & 0x80000000))
    {
        if (pActive)
            *pActive = 0;
        return nullptr;
    }
    D2StatListStrc* pList = pStatList->pParent;
    if (pActive)
        *pActive = pStatList->dwFlags & 0x40000000 ? 0 : 1;
    return pList->pOwner;
}

// 0x00000001401C3BC0
D2UnitStrc* SKILLDESC_SwitchToOtherWeapon(D2UnitStrc* pUnit)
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
        return nullptr;
    if (!ITEMSIsA(reinterpret_cast<UNIT*>(pOther), 45))
        return nullptr;
    if (!ITEMS_IsUsable(pWeapon) || !ITEMS_IsUsable(pOther))
        return nullptr;
    if (pWeapon && STATLIST_GetOwner(pWeapon, nullptr))
        STATLIST_MergeStatLists(pUnit, pWeapon, 0);
    if (pOther && STATLIST_GetOwner(pOther, nullptr))
        STATLIST_MergeStatLists(pUnit, pOther, 1);
    return pOther;
}
