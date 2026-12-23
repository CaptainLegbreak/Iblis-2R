// After Iblis-Codex's UNITS_GetItemComponentId (1.14d, Source/D2Common/UNITS/Units.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory { unsigned signature; };
struct Grid { char pad00[0x18]; D2UnitStrc** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Info;
struct Record_14025BCE0
{
    char unk0x000[0x12B];
    unsigned char b2Handed;                 // 0x12B
};

Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same objects, seen through the types this unit names
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_0000000140284320(D2UnitStrc* pUnit);   // 0x0000000140284320
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
// iblis: differs the same objects, seen through the types this unit names
unsigned char sub_000000014026E580(D2UnitStrc* pItem);   // 0x000000014026E580

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0xFF;
}
inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[nBodyLoc];
    }
    return nullptr;
}
inline D2ItemDataStrc* ITEMS_GetItemDataByType(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData;
    return 0;
}
inline unsigned int ITEMS_CheckItemFlagInline(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemDataByType(pItem))
        return pItemData->dwItemFlags & dwFlag;
    return 0;
}
inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (pItem)
    {
        if (!ITEMS_CheckItemFlagInline(pItem, 0x100))
        {
            if (!ITEMS_CheckItemFlagInline(pItem, 0x4000))
                return 1;
        }
    }
    return 0;
}
inline unsigned int ITEMS_CheckWeaponIfTwoHandedByItemId(unsigned char nVersion, int nItemId)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nItemId);
    D2_ASSERT(pRecord);
    return pRecord->b2Handed;
}
inline unsigned int ITEMS_CheckWeaponIfTwoHanded(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return ITEMS_CheckWeaponIfTwoHandedByItemId(pItem->nItemsTxtVersion, pItem->dwClassId);
    return 0;
}

// The component (the graphics part) an item is drawn as: the left hand's when the unit dual-wields one-handed
// weapons and this is the right hand's, otherwise the item's own.
// 0x0000000140283DD0
unsigned char UNITS_GetItemComponentId(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    const int nBodyLoc = ITEMS_GetBodyLocation(pItem);
    if (nBodyLoc == 5 || nBodyLoc == 4)
    {
        Inventory* pInventory = sub_000000014027D6D0(pUnit);
        D2UnitStrc* pRightHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        if (!ITEMS_CanBeEquipped(pRightHandItem))
            pRightHandItem = 0;
        D2UnitStrc* pLeftHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (!ITEMS_CanBeEquipped(pLeftHandItem))
            pLeftHandItem = 0;
        if (pRightHandItem && pLeftHandItem && !ITEMS_CheckWeaponIfTwoHanded(pRightHandItem) && !ITEMS_CheckWeaponIfTwoHanded(pLeftHandItem)
            && sub_0000000140284320(pUnit) && pItem != sub_0000000140286B70(pInventory))
        {
            return 6;
        }
    }
    return sub_000000014026E580(pItem);
}
