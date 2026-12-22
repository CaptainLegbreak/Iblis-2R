#include "D2Assert.h"

struct D2ItemDataStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char pad0C[4];
    D2ItemDataStrc* pItemData;              // 0x10
};

struct D2ItemExtraDataStrc
{
    char pad00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};

struct D2ItemDataStrc
{
    char pad00[0xA0];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};

struct Inventory_14039FF10
{
    unsigned int dwSignature;               // 0x00
    char pad04[0x0C];
    D2UnitStrc* pFirstItem;                 // 0x10
    char pad18[0x34];
    unsigned int nItemCount;                // 0x4C
};

void* GetPlayerData(D2UnitStrc*); // 0x14027D6D0

static __forceinline D2UnitStrc* UnitIsItem_14039FF10(D2UnitStrc* pItem)
{
    return pItem->dwUnitType != 4 ? nullptr : pItem;
}

static __forceinline D2UnitStrc* GetNextItem_14039FF10(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        D2ItemExtraDataStrc* pExtra = &pItem->pItemData->tExtraData;
        if (pExtra)
            return pExtra->pNextItem;
    }
    return nullptr;
}

// Returns the 1-based position of the item with the given id across the first unit's inventory and then the second
// unit's (when it holds items), or 0 when it is in neither.
// 0x000000014039FF10
unsigned short sub_000000014039FF10(void* pUnused, D2UnitStrc* pUnit, int nItemId, D2UnitStrc* pOther)
{
    if (nItemId == -1)
        return 0;
    Inventory_14039FF10* pInventory = static_cast<Inventory_14039FF10*>(GetPlayerData(pUnit));
    if (!pInventory)
        return 0;
    int nIndex = 1;
    if (pInventory->dwSignature == 0x01020304)
    {
        for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; ++nIndex)
        {
            D2UnitStrc* pAsItem = UnitIsItem_14039FF10(pItem);
            pItem = GetNextItem_14039FF10(pItem);
            if (pAsItem && pAsItem->id == nItemId)
            {
                D2_ASSERT(nIndex < 0x7FFF);
                return (unsigned short)nIndex;
            }
        }
    }
    if (!pOther)
        return 0;
    pInventory = static_cast<Inventory_14039FF10*>(GetPlayerData(pOther));
    if (!pInventory || pInventory->dwSignature != 0x01020304 || pInventory->nItemCount <= 0)
        return 0;
    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; ++nIndex)
    {
        D2UnitStrc* pAsItem = UnitIsItem_14039FF10(pItem);
        pItem = GetNextItem_14039FF10(pItem);
        if (pAsItem && pAsItem->id == nItemId)
        {
            D2_ASSERT(nIndex < 0x7FFF);
            return (unsigned short)nIndex;
        }
    }
    return 0;
}
