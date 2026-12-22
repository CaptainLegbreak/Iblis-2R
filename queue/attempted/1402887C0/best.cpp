// The item is weapon and in a hand: it becomes the inventory's left-hand item when the other hand has no weapon to keep,
// otherwise it stops being it. INVENTORY_UpdateWeaponGUIDOnInsert of 1.14d.
struct ItemData_1402887C0
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
};
struct Unit
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    ItemData_1402887C0* pItemData;          // 0x10
};
struct Inventory
{
    int signature;                          // 0x00
    char unk0x04[0x34];
    int nItemId;                            // 0x38
};
int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980
Unit* sub_0000000140286B70(Inventory* p);   // 0x0000000140286B70

inline unsigned int GetItemFlag(Unit* pItem, unsigned int nFlag)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->dwItemFlags & nFlag : 0;
}
inline unsigned char GetBodyLocation(Unit* pItem)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->nBodyLoc : 0;
}
inline bool CanBeEquipped(Unit* pItem)
{
    if (GetItemFlag(pItem, 0x100))
        return false;
    if (GetItemFlag(pItem, 0x4000))
        return false;
    return true;
}
inline void SetLeftItemGUID(Inventory* pInventory, Unit* pItem, int bSet)
{
    if (pInventory && pInventory->signature == 0x01020304 && pItem && pItem->dwUnitType == 4)
    {
        const int nItemGUID = pItem ? pItem->dwUnitId : -1;
        if (bSet)
            pInventory->nItemId = nItemGUID;
        else if (pInventory->nItemId == nItemGUID)
            pInventory->nItemId = -1;
    }
}

// 0x00000001402887C0
void sub_00000001402887C0(Inventory* pInventory, Unit* pItem)
{
    if (!pInventory)
        return;
    if (!pItem || pItem->dwUnitType != 4)
        return;
    if (!sub_0000000140273980(pItem, 45))
        return;
    const unsigned char nBodyLoc = GetBodyLocation(pItem);
    if (nBodyLoc != 4 && nBodyLoc != 5)
        return;
    if (!CanBeEquipped(pItem))
    {
        SetLeftItemGUID(pInventory, pItem, 0);
        return;
    }
    Unit* pWeapon = sub_0000000140286B70(pInventory);
    if (!pWeapon || !sub_0000000140273980(pWeapon, 45))
    {
        SetLeftItemGUID(pInventory, pItem, 1);
        return;
    }
    if (sub_0000000140273980(pWeapon, 38) && !sub_0000000140273980(pItem, 38))
    {
        SetLeftItemGUID(pInventory, pItem, 1);
        return;
    }
    if (nBodyLoc == 4 && (sub_0000000140273980(pWeapon, 38) || !sub_0000000140273980(pItem, 38)))
    {
        SetLeftItemGUID(pInventory, pItem, 1);
        return;
    }
    SetLeftItemGUID(pInventory, pItem, 0);
}
