// Iblis-Codex: CUNIT_RemoveInventoryUnits (Source/D2Client/UNIT/CUnit.cpp), with ITEM_UpdateItemLink inlined.
#include "D2Assert.h"
#include <emmintrin.h>

struct Inventory;
struct D2UnitStrc;
struct D2ItemExtraDataStrc
{
    Inventory* pParentInv;                  // 0x00
    D2UnitStrc* pPreviousItem;              // 0x08
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0xA0 - 0x1C];
    D2ItemExtraDataStrc tExtra;             // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    void* stats;                            // 0x88
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pFirstItem;                 // 0x10
};

D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_000000014006EE70(int nUnitId, int nUnitType);   // 0x000000014006EE70
int sub_00000001400768E0(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001400768E0
void sub_0000000140252850(unsigned char nVersion, void* stats);   // 0x0000000140252850
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x0000000140284D40
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70

// The way through a vector register leaves no code; it only keeps the compiler from carrying a known unit type from one
// test into the next.
inline int Keep(int n) { return _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)); }
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6;
    return pUnit->dwUnitType; }
inline D2ItemExtraDataStrc* ITEMS_GetExtra(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pItemData) return nullptr; return &pItem->pItemData->tExtra;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData) return nullptr;
    D2ItemExtraDataStrc* pExtra = &pItem->pItemData->tExtra;
    if (!pExtra) return nullptr;
    return pExtra->pNextItem;
}
inline int INVENTORY_GetItemGUID(D2UnitStrc* pItem)
{
    const int nType = UNITS_GetUnitType(pItem);
    if (Keep(nType) != 4) return 0;
    return pItem->dwUnitId;
}
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    D2ItemDataStrc* pData = pItem->dwUnitType == 4 ? pItem->pItemData : nullptr; if (!pData) return 0; return pData->dwItemFlags & dwFlag;
}
inline D2UnitStrc* AsItem(D2UnitStrc* pItem) { return pItem && pItem->dwUnitType == 4 ? pItem : nullptr; }
inline int IsItem(D2UnitStrc* pItem) { return pItem && pItem->dwUnitType == 4; }
inline void CUNIT_Free(D2UnitStrc* pItem) { const int nType = pItem ? pItem->dwUnitType : 6; const int nId = pItem ? pItem->dwUnitId : -1; sub_000000014006EE70(nId, nType); }
inline void INVENTORY_RemoveItemFromInventory(Inventory* pInventory, D2UnitStrc* pItem)
{
    D2ItemDataStrc* pD = pItem->dwUnitType == 4 ? pItem->pItemData : nullptr; if (!pD) return; 
    D2ItemExtraDataStrc* pExtra = ITEMS_GetExtra(pItem); if (pExtra && pExtra->pParentInv == pInventory) INVENTORY_RemoveItem(pItem);
}
inline void ITEM_UpdateItemLink(D2UnitStrc* pItem, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
        sub_0000000140286B70((Inventory*)sub_000000014027D6D0(pUnit));
    if (!ITEMS_CheckItemFlag(pItem, 0x100) && pItem->stats)
        sub_0000000140252850(pItem->tableIndex, pItem->stats);
}

// Takes every item out of a unit's inventory and frees the client's units of them; with bCheckOwner set, an item that
// another unit owns is only taken out.
// 0x0000000140076A60
void sub_0000000140076A60(D2UnitStrc* pUnit, int bCheckOwner)
{
    D2_ASSERT(pUnit);
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pUnit);
    D2UnitStrc* pNext; for (D2UnitStrc* pEntry = INVENTORY_GetFirstItem(pInventory); pEntry; pEntry = pNext) {
        pNext = INVENTORY_GetNextItem(pEntry);
        D2UnitStrc* pItem = sub_000000014006DD30(INVENTORY_GetItemGUID(pEntry), 4);
        if (pItem)
        {
            if (bCheckOwner && sub_00000001400768E0(pUnit, pItem))
            {
                INVENTORY_RemoveItemFromInventory(pInventory, pItem);
            }
            else
            {
                ITEM_UpdateItemLink(pItem, pUnit);
                INVENTORY_RemoveItemFromInventory(pInventory, pItem);
                sub_000000014006EE70(pItem->dwUnitId, UNITS_GetUnitType(pItem));
            }
        }

    }
}
