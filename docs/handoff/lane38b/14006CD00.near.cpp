#include "D2Assert.h"

struct D2UnitStrc;
struct StatList;
struct UnitHashTable_140067470
{
    D2UnitStrc* apFirst[128];               // by the low seven bits of the id
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct D2ItemExtraDataStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
    D2UnitStrc* pPreviousItem;              // 0x08
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x84];
    D2ItemExtraDataStrc pExtraData;         // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_0000000140067700(UnitHashTable_140067470* pTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
D2UnitStrc* sub_000000014023FBB0(D2InventoryStrc* pInventory);   // 0x000000014023FBB0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50

inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType;
}
inline D2ItemExtraDataStrc* ITEMS_GetExtraDataFromItem(D2UnitStrc* pItem)
{
    if (UNITS_GetUnitType(pItem) == 4 && pItem->pItemData)
        return &pItem->pItemData->pExtraData;
    return nullptr;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemExtraDataStrc* pExtra = ITEMS_GetExtraDataFromItem(pItem);
    return pExtra ? pExtra->pNextItem : nullptr;
}
inline D2InventoryStrc* INVENTORY_GetParentInventory(D2UnitStrc* pItem)
{
    D2ItemExtraDataStrc* pExtra = ITEMS_GetExtraDataFromItem(pItem);
    return pExtra ? pExtra->pParentInv : nullptr;
}
inline int INVENTORY_GetItemGUID(D2UnitStrc* pItem)
{
    if (UNITS_GetUnitType(pItem) != 4)
        return 0;
    return pItem->dwUnitId;
}
inline D2UnitStrc* GetClientUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
inline void RemoveUnit_140067700(int nUnitId, int nUnitType)
{
    sub_0000000140067700(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemDataStrc* const pData = pItem->pItemData;
        return pData ? pData->dwItemFlags & nFlag : 0;
    }
    return 0;
}
// Whether another player or monster has the item in its inventory.
inline bool IsHeldByOther(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    UnitHashTable_140067470* pTable = &g_0000000141DCF310[0];
    for (int nType = 0; nType < 2; ++nType)
    {
        for (int i = 0; i < 128; ++i)
        {
            for (D2UnitStrc* pOther = pTable->apFirst[i]; pOther; pOther = pOther->pListNext)
            {
                if (pUnit == pOther)
                    continue;
                for (D2UnitStrc* p = INVENTORY_GetFirstItem(sub_0000000140236970(pOther)); p; p = INVENTORY_GetNextItem(p))
                {
                    D2_ASSERT(p->dwUnitType == 4);
                    if (p == pItem)
                        return true;
                }
            }
        }
        pTable = &g_0000000141DCF310[1];
    }
    return false;
}

// Empties a client unit's inventory: each item is taken out and, unless someone else has it (looked up only when
// asked), its unit is removed.
// 0x000000014006CD00
void sub_000000014006CD00(D2UnitStrc* pUnit, int bCheckOthers)
{
    D2_ASSERT(pUnit);
    D2InventoryStrc* const pInventory = sub_0000000140236970(pUnit);
    D2UnitStrc* pNext;
    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory); pItem; pItem = pNext)
    {
        pNext = INVENTORY_GetNextItem(pItem);
        D2UnitStrc* const pClientItem = GetClientUnit(INVENTORY_GetItemGUID(pItem), 4);
        if (!pClientItem)
            continue;
        if (bCheckOthers && IsHeldByOther(pUnit, pClientItem))
        {
            if (INVENTORY_GetParentInventory(pClientItem) == pInventory)
                INVENTORY_RemoveItem(pClientItem);
            continue;
        }
        if (pUnit->dwUnitType == 0)
            sub_000000014023FBB0(sub_0000000140236970(pUnit));
        if (!ITEMS_CheckItemFlag(pClientItem, 0x100))
        {
            if (pClientItem->stats)
                sub_000000014020D2B0(pClientItem->nItemsTxtVersion, pClientItem->stats);
        }
        if (INVENTORY_GetParentInventory(pClientItem) == pInventory)
            INVENTORY_RemoveItem(pClientItem);
        RemoveUnit_140067700(pClientItem->dwUnitId, pClientItem->dwUnitType);
    }
}
