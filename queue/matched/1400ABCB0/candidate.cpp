#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct ItemPlace_14032B810
{
    char _unk0x00[0x04];
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    unsigned char nMode;                    // 0x08
    char _unk0x09[0x7];
    unsigned char nPage;               // 0x10
    char _unk0x11[0x7];
};

struct D2ItemDataStrc
{
    char _unk0x00[0x55];
    unsigned char nInvPage;                 // 0x55
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0xC];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2InventoryStrc;

struct D2GSPacketSrv9C
{
    char _unk0x00[0x04];
    int nItemId;                            // 0x04
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
inline D2UnitStrc* CLIENT_GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void sub_00000001400A7B50(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bArg);   // 0x00000001400A7B50
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140237520(D2UnitStrc* pUnit, int nX);   // 0x0000000140237520
void sub_0000000140237590(D2UnitStrc* pUnit, int nY);   // 0x0000000140237590
int ITEMSIsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs this unit declares it on its own view of the same types
void ITEM_ApplyItemStats(D2UnitStrc* pItem, D2UnitStrc* pUnit, int n3, int n4);   // 0x00000001400A6680
int INVENTORY_PlaceItemInSocket(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x000000014023ED00
// iblis: differs the caller tests what it returns
int sub_0000000140240480(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nSlot);   // 0x0000000140240480
void sub_00000001400AE410(D2UnitStrc* pUnit);   // 0x00000001400AE410
// iblis: differs this unit declares it on its own view of the same types

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nPage;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

// Moves the packet's item to its belt slot in the player's inventory (ITEM_HandleBeltSwap calls it, Iblis-Codex).
// 0x00000001400ABCB0
void sub_00000001400ABCB0(D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace)
{
    D2UnitStrc* pPlayer = reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex));
    D2_ASSERT(pPlayer);
    D2UnitStrc* pItem = CLIENT_GetUnit(pPacket->nItemId, 4);
    if (!pItem)
        return;
    const unsigned char nPage = pPlace->nPage;
    sub_00000001400A7B50(pItem, nullptr, 0, 0, pPlace->nMode, 0);
    ITEMS_SetInvPage(pItem, nPage);
    D2InventoryStrc* pInventory = sub_0000000140236970(pPlayer);
    D2_ASSERT(pInventory);
    sub_0000000140237520(pItem, pPlace->nX);
    sub_0000000140237590(pItem, pPlace->nY);
    if (ITEMSIsA(pItem, 13))
        ITEM_ApplyItemStats(pItem, pPlayer, 0, 0);   // the original third argument isn't known: the callee ignores it
    if (INVENTORY_PlaceItemInSocket(pInventory, pItem))
        D2_ASSERT(sub_0000000140240480(pInventory, pItem, UNITS_GetX(pItem)));
    sub_00000001400AE410(pItem);
}
