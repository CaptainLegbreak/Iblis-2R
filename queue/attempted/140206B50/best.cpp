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
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct D2InventoryGridStrc
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, GridInfo* pInfo);   // 0x0000000140285100
int sub_0000000140284320(D2UnitStrc* pUnit);   // 0x0000000140284320
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* sub_0000000140286B70(D2InventoryStrc* pInventory);   // 0x0000000140286B70
void sub_0000000140254D30(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bAttach);   // 0x0000000140254D30
int sub_0000000140273980(void* pItem, int nItemType);   // 0x0000000140273980

// The masked flags themselves, not a bool.
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0;
}

// 0x0000000140206B50
D2UnitStrc* sub_0000000140206B50(D2UnitStrc* pUnit)
{
    if (!sub_0000000140284320(pUnit))
        return nullptr;
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return nullptr;
    D2UnitStrc* pWeapon = sub_0000000140286B70(pInventory);
    if (!pWeapon)
        return nullptr;

    const unsigned char nBodyLoc = ITEMS_GetBodyLocation(pWeapon);
    D2UnitStrc* pOther = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc == 4 ? 5 : 4);
    if (pOther && pOther != pWeapon)
    {
        if (sub_0000000140273980(pOther, 45) && ITEMS_CanBeEquipped(pWeapon) && ITEMS_CanBeEquipped(pOther))
        {
            sub_0000000140254D30(pUnit, pOther, 0);
            sub_0000000140254D30(pUnit, pWeapon, 1);
            return pWeapon;
        }
    }
    if (ITEMS_CanBeEquipped(pWeapon))
        sub_0000000140254D30(pUnit, pWeapon, 1);
    return pWeapon;
}
