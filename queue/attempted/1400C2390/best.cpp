// ITEM_SwapBodyItem
// After Iblis-Codex's ITEM_SwapBodyItem (1.14d 0x004C3980, Source/D2Client/UNIT/Item.cpp): the server swapped an
// equipped item; take the old one off, make the new item and put it on the body location the packet names.
#include "D2Assert.h"

struct GridInfo;
struct ItemPlace_14032B810;
struct ItemPacket_1400BDC60;

struct D2ItemDataStrc
{
    char _unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char _unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};

struct D2InventoryGridStrc
{
    char _unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};

#pragma pack(push, 1)
struct D2GSPacketSrv9D
{
    char _unk0x00[0x04];
    int nItemId;                            // 0x04
    unsigned char nUnitType;                // 0x08
    int nUnitId;                            // 0x09
};
#pragma pack(pop)

struct D2ItemSaveStrc
{
    char _unk0x00[0x0C];
    unsigned int dwFlags;                   // 0x0C
    char _unk0x10[0x01];
    unsigned char nBodyLoc;                 // 0x11
};

extern GridInfo g_GridInfo;   // 0x0000000141995918

D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, unsigned long long nIndex, const GridInfo* pInfo);   // 0x0000000140285100
void sub_00000001400C2260(D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001400C2260
D2UnitStrc* sub_00000001400BDC60(unsigned char nVersion, const D2GSPacketSrv9D* pPacket, const D2ItemSaveStrc* pPlace, void* pUnused4, void* pUnused5, int nUnused6, int bLocal);   // 0x00000001400BDC60
int INVENTORY_PlaceItemInSocket(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nUnused);   // 0x0000000140285CC0
int sub_00000001402852F0(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nBodyLoc, int nArg4, int nArg5, int nArg6);   // 0x00000001402852F0
// iblis: differs the seventh argument is never passed here
void sub_00000001400BE470(D2UnitStrc* pUnit);   // 0x00000001400BE470
void sub_00000001400BD550(D2UnitStrc* pUnit);   // 0x00000001400BD550
void sub_00000001402887C0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x00000001402887C0
void sub_00000001400E22F0(D2UnitStrc* pUnit);   // 0x00000001400E22F0
void sub_00000001400BD600(D2UnitStrc* pItem, D2UnitStrc* pUnit, int n3, int n4);   // 0x00000001400BD600
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
void sub_00000001400E2A20(D2UnitStrc* pUnit);   // 0x00000001400E2A20
// iblis: differs the mode argument is never passed here
void sub_00000001400C5930(D2UnitStrc* pUnit);   // 0x00000001400C5930

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem->pItemData;
    return nullptr;
}
inline void ITEMS_SetBodyLocation(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (pItemData)
        pItemData->nBodyLoc = nBodyLoc;
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (pInventory && pInventory->dwSignature == 0x1020304 && nBodyLoc < 13)
    {
        D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
        if (pGrid)
            return pGrid->ppItems[nBodyLoc];
    }
    return nullptr;
}

inline int INVENTORY_PlaceItemInBodyLoc(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nBodyLoc)
{
    if (nBodyLoc >= 13)
        return 0;
    return sub_00000001402852F0(pInventory, pItem, nBodyLoc, 0, 0, 0);
}

// 0x00000001400C2390
void ITEM_SwapBodyItem(D2GSPacketSrv9D* pPacket, D2ItemSaveStrc* pItemSave)
{
    D2UnitStrc* pUnit = sub_000000014006DD30(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;

    D2_ASSERT(pUnit->dwUnitType == 0);

    D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit);
    D2_ASSERT(pInventory);
    D2_ASSERT(pItemSave->dwFlags & 1);

    D2UnitStrc* pOldItem = sub_000000014006DD30(pPacket->nItemId, 4);
    if (pOldItem)
        sub_00000001400C2260(pUnit, pOldItem);

    D2UnitStrc* pBodyItem = INVENTORY_GetItemFromBodyLoc(pInventory, pItemSave->nBodyLoc);
    if (pBodyItem)
        sub_00000001400C2260(pUnit, pBodyItem);

    D2UnitStrc* pItem = sub_00000001400BDC60(pUnit->nDataSet, pPacket, pItemSave, nullptr, nullptr, 0, 0);
    D2_ASSERT(pItem);

    ITEMS_SetBodyLocation(pItem, pItemSave->nBodyLoc);

    if (!INVENTORY_PlaceItemInSocket(pInventory, pItem, 0))
        return;

    if (!INVENTORY_PlaceItemInBodyLoc(pInventory, pItem, pItemSave->nBodyLoc))
        return;

    if (pItemSave->nBodyLoc != 4 && pItemSave->nBodyLoc != 5)
    {
        sub_00000001400BE470(pUnit);
        sub_00000001400BE470(pUnit);
    }
    else
    {
        sub_00000001400BD550(pUnit);
        sub_00000001402887C0(pInventory, pItem);
        sub_00000001400E22F0(pUnit);
        sub_00000001400BD600(pItem, pUnit, 0, 0);
        sub_00000001400BE470(pUnit);
        sub_00000001400BE470(pUnit);
        sub_0000000140273EC0(pItem->nDataSet, pItem->dwClassId);
        sub_00000001400E2A20(pUnit);
    }

    sub_00000001400C5930(pItem);
}
