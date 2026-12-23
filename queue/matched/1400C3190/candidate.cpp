#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct ItemPlace_14032B810
{
    char _unk0x00[0x04];
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    unsigned char nMode;                    // 0x08
    char _unk0x09[0x10 - 0x09];
    unsigned char nPage;               // 0x10
    char _unk0x11[0x18 - 0x11];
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
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x38 - 0x18];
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

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nPlayer);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001400BED40(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bArg);   // 0x00000001400BED40
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs this unit declares it on its own view of the same types
void sub_000000014027E470(D2UnitStrc* pUnit, int nX);   // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc* pUnit, int nY);   // 0x000000014027E4E0
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001400BD600(D2UnitStrc* pItem, D2UnitStrc* pUnit, int n3, int n4);   // 0x00000001400BD600
int sub_0000000140285CC0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140285CC0
// iblis: differs the caller tests what it returns
int sub_0000000140287420(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nSlot);   // 0x0000000140287420
void sub_00000001400C5930(D2UnitStrc* pUnit);   // 0x00000001400C5930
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
// 0x00000001400C3190
void sub_00000001400C3190(D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace)
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    D2UnitStrc* pItem = sub_000000014006DD30(pPacket->nItemId, 4);
    if (!pItem)
        return;
    const unsigned char nPage = pPlace->nPage;
    sub_00000001400BED40(pItem, nullptr, 0, 0, pPlace->nMode, 0);
    ITEMS_SetInvPage(pItem, nPage);
    D2InventoryStrc* pInventory = sub_000000014027D6D0(pPlayer);
    D2_ASSERT(pInventory);
    sub_000000014027E470(pItem, pPlace->nX);
    sub_000000014027E4E0(pItem, pPlace->nY);
    if (IsA(pItem, 13))
        sub_00000001400BD600(pItem, pPlayer, 0, 0);   // the original third argument isn't known: the callee ignores it
    if (sub_0000000140285CC0(pInventory, pItem))
        D2_ASSERT(sub_0000000140287420(pInventory, pItem, UNITS_GetX(pItem)));
    sub_00000001400C5930(pItem);
}
