// iblis: std:c++17
#include "D2Assert.h"

// A lambda over an inventory's storage: puts the item stored at a position into the inventory itself. The item must be
// loose (no inventory, no room); it takes the position's mode, body location and page, and must end up exactly there.

struct D2InventoryStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct ItemPosition_1402D93D0
{
    int type;                               // 0x00
    int location;                           // 0x04
    unsigned short x;                       // 0x08
    unsigned short y;                       // 0x0A
    int mode;                               // 0x0C
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct Storage
{
    D2UnitStrc* pOwner;                     // 0x00
    D2InventoryStrc* pInventory;            // 0x08
    D2GameStrc* pGame;                      // 0x10
};
struct D2ItemExtraStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
};
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0xA0 - 0x56];
    D2ItemExtraStrc tExtra;                 // 0xA0
};
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int mode;                               // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

void** sub_00000001402D77D0(Storage* self, ItemPosition_1402D93D0* position);   // 0x00000001402D77D0
// iblis: differs its own source calls the position Position, a name another unit has for a pair of coordinates
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
void sub_000000014023FEC0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x000000014023FEC0
// iblis: differs its own source names the same units differently (Inventory, Unit)
int sub_0000000140240480(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nSlot);   // 0x0000000140240480
int sub_000000014023E300(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nPage, int nRecord, int nUnused);   // 0x000000014023E300
void INVENTORY_UpdateWeaponGUIDOnInsert(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140241890
// iblis: differs its own source names the same units differently (Inventory, Unit)
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline D2InventoryStrc* ITEMS_GetParentInventory(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        D2ItemExtraStrc* pExtra = &pItem->pItemData->tExtra;
        if (pExtra)
            return pExtra->pParentInv;
    }
    return nullptr;
}
// The inventory of a unit that has to be an item.
inline D2InventoryStrc* ITEMS_GetParentInventoryChecked(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
        return ITEMS_GetParentInventory(pItem);
    D2_ASSERT(false);
    return nullptr;
}
inline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    const int nType = UNITS_GetUnitType(pItem);
    if (nType == 4 && pItem->pItemData)
        pItem->pItemData->nBodyLoc = nBodyLoc;
}
inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    const int nType = UNITS_GetUnitType(pItem);
    if (nType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nPage;
}
inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    return !pItem->pItemData ? 0 : pItem->pItemData->nBodyLoc;
}
inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemDataStrc* pData = pItem->pItemData;
        if (pData == nullptr)
            return 0xFF;
        return pData->nInvPage;
    }
    return 0xFF;
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
inline int INVENTORY_PlaceItemAtInventoryPage(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nInventoryRecordId, int nUnused, unsigned char nPage)
{
    if (!pInventory)
        return 0;
    return sub_000000014023E300(pInventory, pItem, nX, nY, nPage + 2, nInventoryRecordId, nUnused);
}
inline int INVENTORY_PlaceItemInBodyLoc(D2InventoryStrc* pInventory, D2UnitStrc* pItem, unsigned int nBodyLoc)
{
    if (!pInventory || nBodyLoc > 12)
        return 0;
    return sub_000000014023E300(pInventory, pItem, nBodyLoc, 0, 0, 0, 0);
}
inline ItemPosition_1402D93D0 GetPosition(D2UnitStrc* pItem)
{
    ItemPosition_1402D93D0 tPosition;
    tPosition.type = pItem->mode;
    tPosition.location = ITEMS_GetInvPage(pItem);
    tPosition.x = UNITS_GetXPosition(pItem);
    tPosition.y = (unsigned short)UNITS_GetYPosition(pItem);
    tPosition.mode = ITEMS_GetBodyLoc(pItem);
    return tPosition;
}

struct Lambda_1402D93D0
{
    Storage* pStorage;

    void operator()(ItemPosition_1402D93D0* pPosition) const;
};

// 0x00000001402D93D0
void Lambda_1402D93D0::operator()(ItemPosition_1402D93D0* pPosition) const
{
    D2UnitStrc* pItem = (D2UnitStrc*)*sub_00000001402D77D0(pStorage, pPosition);
    D2_ASSERT(pItem && pItem->dwUnitType == 4);
    D2_ASSERT(!ITEMS_GetParentInventory(pItem));
    D2_ASSERT(!UNITS_GetRoom(pItem));

    switch (pPosition->type)
    {
    case 0:
    {
        UNITS_ChangeAnimMode(pItem, 0);
        ITEMS_SetBodyLoc(pItem, 0);
        const unsigned char nPage = (unsigned char)pPosition->location;
        const int nRecord = sub_00000001402385C0(pStorage->pOwner, nPage, pStorage->pGame->nItemFormat != 1);
        INVENTORY_PlaceItemAtInventoryPage(pStorage->pInventory, pItem, pPosition->x, pPosition->y, nRecord, 0, nPage);
        break;
    }
    case 1:
        UNITS_ChangeAnimMode(pItem, 1);
        ITEMS_SetBodyLoc(pItem, (unsigned char)pPosition->mode);
        ITEMS_SetInvPage(pItem, 0xFF);
        INVENTORY_PlaceItemInBodyLoc(pStorage->pInventory, pItem, pPosition->mode);
        if (ITEMS_GetBodyLoc(pItem) == 4 || ITEMS_GetBodyLoc(pItem) == 5)
            INVENTORY_UpdateWeaponGUIDOnInsert(pStorage->pInventory, pItem);
        break;
    case 2:
        UNITS_ChangeAnimMode(pItem, 2);
        ITEMS_SetBodyLoc(pItem, 0);
        ITEMS_SetInvPage(pItem, 0xFF);
        sub_0000000140240480(pStorage->pInventory, pItem, pPosition->x);
        break;
    case 4:
        UNITS_ChangeAnimMode(pItem, 4);
        ITEMS_SetBodyLoc(pItem, 0);
        ITEMS_SetInvPage(pItem, 0xFF);
        sub_000000014023FEC0(pStorage->pInventory, pItem);
        break;
    }

    const ItemPosition_1402D93D0 tPosition = GetPosition(pItem);
    D2_ASSERT(tPosition.type == pPosition->type && tPosition.mode == pPosition->mode && tPosition.location == pPosition->location &&
              tPosition.x == pPosition->x && tPosition.y == pPosition->y);
    D2_ASSERT(ITEMS_GetParentInventoryChecked(pItem) == pStorage->pInventory);
}
