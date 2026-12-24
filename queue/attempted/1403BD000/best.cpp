// Sends a player every item of an inventory: each item is marked while it is sent, with its position, page, body
// location, mode and whether it holds items of its own.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x34];
    unsigned int nItemCount;                // 0x4C
};
struct D2ItemExtraDataStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nInvPage;                 // 0x54
    unsigned char nBodyLoc;                 // 0x55
    char unk0x56[0x4A];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2ClientStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[4];
    int dwAnimMode;                         // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0xC0];
    D2ClientStrc* pClient;                  // 0x0D8
    char unk0x0E0[0x48];
    unsigned int dwFlagEx;                  // 0x128
    char unk0x12C[0x91];
    unsigned char nDataSet;                 // 0x1BD
};
struct Record_14025BCE0
{
    char unk0x000[0x147];
    unsigned char nHasInv;                  // 0x147
};
struct D2PathPointStrc { unsigned short X, Y; };

D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_00000001403923A0(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int bHasItems, int a5, int nMode, unsigned char nBodyLoc, unsigned char nInvPage, D2PathPointStrc tPosition);   // 0x00000001403923A0

inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem;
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

inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nInvPage;
    return 0;
}

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0xFF;
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (pUnit)
        return pUnit->dwAnimMode;
    return 0;
}

inline int ITEMS_HasItems(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nDataSet, pItem->dwClassId);
        const unsigned char nHasInv = pRecord ? pRecord->nHasInv : 0;
        if (nHasInv)
        {
            D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_000000014027D6D0(pItem);
            if (pInventory && pInventory->dwSignature == 0x1020304 && pInventory->nItemCount > 0)
                return 1;
        }
    }
    return 0;
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    return pPlayer->pClient;
}

// 0x00000001403BD000
void sub_00000001403BD000(D2UnitStrc* pPlayer, D2InventoryStrc* pInventory)
{
    D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory);
    while (pItem)
    {
        D2UnitStrc* pInvItem = INVENTORY_UnitIsItem(pItem);
        pItem = INVENTORY_GetNextItem(pItem);
        if (pInvItem)
            pInvItem->dwFlagEx |= 4;

        const D2PathPointStrc tPosition = sub_000000014027E790(pInvItem);
        const unsigned char nInvPage = ITEMS_GetInvPage(pInvItem);
        const unsigned char nBodyLoc = ITEMS_GetBodyLocation(pInvItem);
        const int nMode = UNITS_GetAnimMode(pInvItem);
        const int bHasItems = ITEMS_HasItems(pInvItem);
        sub_00000001403923A0(SUNIT_GetClient(pPlayer), pPlayer, pInvItem, bHasItems, 0, nMode, nBodyLoc, nInvPage, tPosition);

        if (pInvItem)
            pInvItem->dwFlagEx &= ~4;
    }
}
