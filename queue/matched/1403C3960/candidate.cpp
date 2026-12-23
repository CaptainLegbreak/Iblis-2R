// Tells whether an item is one a trading player may handle: the player must be owned by pOwner and trading (state 2 or 3); the item is the inventory cursor item or in the inventory (own, or the gamble one).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x28];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2ItemExtraDataStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct InventoryPtr_1403C3960
{
    D2InventoryStrc* pObject;
};
struct D2PlayerDataStrc
{
    char unk0x000[0xF8];
    int nOwnerId;                           // 0xF8
    unsigned short nTradeNpc;               // 0xFC
    char unk0x0FE[2];
    unsigned char nState;                   // 0x100
    char unk0x101[7];
    InventoryPtr_1403C3960 tGamble;         // 0x108
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[4];
    int dwUnitId;                           // 0x08
    char unk0x0C[4];
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x10
        D2ItemDataStrc* pItemData;          // 0x10
    };
};
struct D2NpcRecordStrc
{
    unsigned short nNPC;                    // 0x00
    char unk0x02[6];
    D2InventoryStrc* pGambleInventory;      // 0x08
    char unk0x10[0x68];
};
struct D2GameStrc
{
    char unk0x0000[0x3838];
    D2NpcRecordStrc* pNpcRecords;          // 0x3838
    unsigned long long nNpcRecords;             // 0x3840
};

void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
unsigned long long sub_000000014039F4B0(D2UnitStrc* pSource, int nFilter);   // 0x000000014039F4B0

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit)
{
    return (D2InventoryStrc*)sub_000000014027D6D0(pUnit);
}

inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}

inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2ItemExtraDataStrc* INVENTORY_GetItemExtraDataFromItem(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtraData;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemExtraDataStrc* pItemExtraData = INVENTORY_GetItemExtraDataFromItem(pItem);
    if (pItemExtraData)
        return pItemExtraData->pNextItem;
    return nullptr;
}

inline D2NpcRecordStrc* sub_FindNpcRecord(D2GameStrc* pGame, unsigned short nKey)
{
    D2NpcRecordStrc* pEntries = pGame->pNpcRecords;
    for (int i = 0; i < pGame->nNpcRecords; ++i)
    {
        if (pEntries[i].nNPC == nKey)
            return &pEntries[i];
    }
    D2_ASSERT(nKey);
    return nullptr;
}

// 0x00000001403C3960
int sub_00000001403C3960(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2UnitStrc* pItem, int bOwnInventory)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);
    int nOwnerId = -1;
    if (pOwner)
        nOwnerId = pOwner->dwUnitId;
    if (pPlayerData->nOwnerId != nOwnerId)
        return 0;

    if (pPlayerData->nState != 2 && pPlayerData->nState != 3)
        return 0;

    if (!sub_000000014039F4B0(pOwner, pUnit->dwUnitId))
        return 0;

    if (bOwnInventory)
    {
        if (UNITS_GetPlayerData(pUnit)->nState == 2)
            return 1;

        if (pItem == INVENTORY_GetCursorItem(UNITS_GetInventory(pUnit)))
            return 1;

        for (D2UnitStrc* pInvItem = INVENTORY_GetFirstItem(UNITS_GetInventory(pUnit)); pInvItem; pInvItem = INVENTORY_GetNextItem(pInvItem))
        {
            if (pInvItem == pItem)
                return 1;
        }
        return 0;
    }

    D2PlayerDataStrc* pData = UNITS_GetPlayerData(pUnit);
    D2InventoryStrc* pInventory;
    if (pData->nState == 3)
        pInventory = pData->tGamble.pObject;
    else
        pInventory = sub_FindNpcRecord(pGame, pData->nTradeNpc)->pGambleInventory;

    if (!pInventory)
        return 0;

    if (pItem == INVENTORY_GetCursorItem(pInventory))
        return 1;

    for (D2UnitStrc* pInvItem = INVENTORY_GetFirstItem(pInventory); pInvItem; pInvItem = INVENTORY_GetNextItem(pInvItem))
    {
        if (pInvItem == pItem)
            return 1;
    }
    return 0;
}
