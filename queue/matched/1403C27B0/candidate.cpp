// Tells the player's client about every item in the inventory, then about the item on the cursor.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};

// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    ItemPosition(D2UnitStrc* pItem);
};

struct D2ItemExtraDataStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};

struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0x4A];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    int unk0x08;
    int unk0x0C;
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
};

struct Inventory_140240250
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x28];
    D2UnitStrc* pCursorItem;                // 0x40
};

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120

inline D2UnitStrc* INVENTORY_GetFirstItem(Inventory_140240250* pInventory)
{
    if (pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_GetCursorItem(Inventory_140240250* pInventory)
{
    if (pInventory->dwSignature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        D2ItemExtraDataStrc* pExtraData = &pItem->pItemData->tExtraData;
        if (pExtraData)
            return pExtraData->pNextItem;
    }
    return nullptr;
}

inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nInvPage;
    }
    return 0xFF;
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->nBodyLoc;
    }
    return 0;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nX;
    return 0;
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nY;
    return 0;
}

// Where the item is now.
__forceinline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = pItem->mode;
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = static_cast<unsigned short>(UNITS_GetXPosition(pItem));
    tPoint.Y = static_cast<unsigned short>(UNITS_GetYPosition(pItem));
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}

// 0x00000001403C27B0
void sub_00000001403C27B0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Inventory_140240250* pInventory = static_cast<Inventory_140240250*>(sub_0000000140236970(pUnit));
    D2_ASSERT(pInventory);

    D2UnitStrc* pItem = INVENTORY_GetFirstItem(pInventory);
    if (pItem)
    {
        do
        {
            int nFlags = 0;
            const ItemPosition tPosition(pItem);
            switch (tPosition.nMode)
            {
            case 0:
                nFlags = 2;
                break;
            case 1:
                nFlags = 8;
                break;
            case 2:
                nFlags = 0x400;
                break;
            }
            sub_0000000140347120(pGame, pUnit, pItem, 1, nFlags, tPosition.nMode, tPosition.nPage, tPosition.nBodyLoc, tPosition.tPoint);
            pItem = INVENTORY_GetNextItem(pItem);
        } while (pItem);
    }

     D2UnitStrc* pCursorItem = INVENTORY_GetCursorItem(pInventory);
    if (pCursorItem)
    {
        const ItemPosition tPosition(pCursorItem);
        sub_0000000140347120(pGame, pUnit, pCursorItem, 1, 0x100000, tPosition.nMode, tPosition.nPage, tPosition.nBodyLoc, tPosition.tPoint);
    }
}
