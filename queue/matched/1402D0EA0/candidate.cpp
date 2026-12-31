// iblis: std:c++17
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};
struct StaticPath_1402D0EA0
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct DynamicPath_1402D0EA0
{
    unsigned short nXFraction;              // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nYFraction;              // 0x04
    unsigned short nY;                      // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x38 - 0x18];
    union
    {
        DynamicPath_1402D0EA0* pDynamicPath;    // 0x038
        StaticPath_1402D0EA0* pStaticPath;      // 0x038
    };
    char unk0x040[0xB2 - 0x40];
    unsigned short nSoundId;                         // 0x0B2
    char unk0x0B4[4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char unk0x0C0[0xD8 - 0xC0];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0x0E0[0x124 - 0xE0];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x158 - 0x12C];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0xA8 - 0x44];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
// One place an item can be: in a grid, on the body, in the belt or on the cursor.
struct RawPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C
};
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor (0x140243430).
    __forceinline ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
    __forceinline ItemPosition(int nItemPage, D2PathPointStrc tCell)
    {
        nMode = 0;
        nPage = nItemPage;
        tPoint = tCell;
        nBodyLoc = 0;
    }
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_000000014023F460(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs the same object, seen through the types this unit names
// A place that may be missing.
struct OptionalPosition
{
    alignas(4) char tValue[16];             // 0x00
    bool bSet;                              // 0x10

    OptionalPosition() {}
    ~OptionalPosition() {}
    __forceinline bool HasValue() const { return bSet; }
    __forceinline const ItemPosition& Value() const { return reinterpret_cast<const ItemPosition&>(tValue); }
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x40 - 4];
    D2UnitStrc* pCursorItem;                // 0x40
};
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840
void sub_0000000140237A30(D2UnitStrc* pUnit);   // 0x0000000140237A30
void sub_0000000140262690(D2UnitStrc* pUnit);   // 0x0000000140262690
void sub_0000000140347870(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140347870
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
int sub_00000001402278A0(D2UnitStrc* pItem);   // 0x00000001402278A0
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void D2GAME_PickupGold(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D0290
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
bool ITEMMODE_AddScrollToMatchingBook(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D0B00
OptionalPosition* sub_00000001402D0D30(OptionalPosition* pResult, D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D0D30
// iblis: differs the result goes to an optional of this unit's own; same registers and sizes
void D2GAME_DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001402E7500
// noalias: the link knew that it keeps no pointer to the position.
__declspec(noalias) bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120

__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline int UNITS_GetUnitId(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitId : -1; }
__forceinline int UNITS_GetMode(const D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
__forceinline void DUNGEON_GetAdjacentRooms(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRooms, unsigned int* pnRooms)
{
    D2_ASSERT(pRoom);
    *pppRooms = pRoom->ppRoomList;
    *pnRooms = pRoom->nNumRooms;
}
__forceinline D2UnitStrc* DUNGEON_GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

__forceinline bool ITEMS_IsOnGround(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return true;
    return !pItem->pItemData->nBodyLoc && pItem->pItemData->nInvPage == 0xFF;
}
__forceinline D2UnitStrc* INVENTORY_GetCursorItem(void* p)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(p);
    if (!pInventory || pInventory->dwSignature != 0x01020304)
        return nullptr;
    return pInventory->pCursorItem;
}
__forceinline D2GameStrc* UNITS_GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}
__forceinline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pTarget)
{
    pUnit->pSoundSync = pTarget;
    pUnit->nSoundId = nSound;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}
// The same with the two stores the other way round.
__forceinline void SUNIT_AttachSoundFirst(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pTarget)
{
    pUnit->nSoundId = nSound;
    pUnit->pSoundSync = pTarget;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}
__forceinline void UNITS_RefreshInventory(D2UnitStrc* pUnit)
{
    sub_0000000140262540(pUnit);
    pUnit->secondaryFlags |= 1;
    // non-original: an empty loop that leaves no code; the flags are read again after it.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (pUnit->dwUnitType == 0)
        pUnit->secondaryFlags |= 2;
}
__forceinline D2PathPointStrc MakePoint(int nX, int nY)
{
    D2PathPointStrc t;
    t.X = (unsigned short)nX;
    t.Y = (unsigned short)nY;
    return t;
}

// Picks an item up from the ground: gold and scrolls go where they belong, anything else to the cursor, to the first
// free place or to the box; what finds no place is dropped again.
// 0x00000001402D0EA0
bool sub_00000001402D0EA0(D2UnitStrc* pUnit, unsigned int nItemId, bool bAuto, int nRange, bool bCollision, bool bBox)
{
    D2ActiveRoomStrc** ppRooms = nullptr;
    unsigned int nRooms = 0;
    DUNGEON_GetAdjacentRooms(UNITS_GetRoom(pUnit), &ppRooms, &nRooms);
    const unsigned int nId = nItemId;
    D2UnitStrc* pItem = nullptr;
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        for (D2UnitStrc* p = DUNGEON_GetFirstUnit(ppRooms[i]); p; p = p->pRoomNext)
        {
            if (UNITS_GetType(p) == 4 && UNITS_GetUnitId(p) == nId)
                pItem = p;
        }
    }
    if (!pItem)
        return false;
    if (bCollision && UNITS_TestCollisionBetweenInteractingUnits(pUnit, pItem, 0x804))
        return false;
    if (!(pItem->dwFlagEx & 2))
        return false;
    if (INVENTORY_GetCursorItem(sub_0000000140236970(pUnit)))
        return false;
    if ((unsigned int)sub_00000001402817F0(pUnit, pItem) > (unsigned int)nRange)
        return false;
    if (UNITS_GetMode(pItem) != 3 || !ITEMS_IsOnGround(pItem))
        return false;
    sub_0000000140347870(UNITS_GetGame(pUnit), pItem);
    const D2PathPointStrc tPlace = sub_0000000140237840(pItem);
    sub_0000000140237A30(pItem);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pItem);
    sub_0000000140262690(pItem);
    pItem->dwFlagEx &= ~2;
    pItem->dwFlagEx &= ~0x2000000;
    if (sub_0000000140227820(pItem) == 4)
    {
        SUNIT_AttachSound(pUnit, (unsigned short)(sub_00000001402278A0(pItem) + 0x65), pUnit);
        D2GAME_PickupGold(UNITS_GetGame(pUnit), pUnit, pItem);
        sub_00000001402E4020(UNITS_GetGame(pItem), pItem);
        return true;
    }
    RawPosition tStore;
    ItemPosition& tTo = reinterpret_cast<ItemPosition&>(tStore);
    tTo = ItemPosition();
    if (bAuto)
    {
        // The callee never reads its first argument and the original does not set it.
        if (ITEMMODE_AddScrollToMatchingBook(nullptr, pUnit, pItem))
        {
            SUNIT_AttachSound(pUnit, 1, pUnit);
            sub_00000001402E4020(UNITS_GetGame(pItem), pItem);
            UNITS_RefreshInventory(pUnit);
            return true;
        }
        OptionalPosition tFound;
        sub_00000001402D0D30(&tFound, UNITS_GetGame(pUnit), pUnit, pItem);
        if (tFound.HasValue())
            tTo = tFound.Value();
        else
        {
            D2GAME_DropItem(UNITS_GetGame(pItem), nullptr, pItem, pRoom, tPlace.X, tPlace.Y);
            SUNIT_AttachSound(pUnit, 0x18, pUnit);
            return false;
        }
    }
    else if (bBox)
    {
        const int nGrid = sub_00000001402385C0(pUnit, 3, UNITS_GetGame(pUnit)->nItemsTxtVersion != 1);
        void* pInventory = sub_0000000140236970(pUnit);
        int nX;
        int nY;
        if (!sub_000000014023F460(pInventory, pItem, nGrid, &nX, &nY, 3))
        {
            D2GAME_DropItem(UNITS_GetGame(pItem), nullptr, pItem, pRoom, tPlace.X, tPlace.Y);
            SUNIT_AttachSound(pUnit, 0x18, pUnit);
            return false;
        }
        tTo = ItemPosition(3, MakePoint(nX, nY));
    }
    if (!sub_00000001402D13C0(pUnit, &tTo, reinterpret_cast<int*>(&nItemId), 1, false))
    {
        SUNIT_AttachSound(pUnit, 0x14, pUnit);
        D2GAME_DropItem(UNITS_GetGame(pItem), nullptr, pItem, pRoom, tPlace.X, tPlace.Y);
        return false;
    }
    if (!(pUnit->dwFlagEx & 0x400))
        SUNIT_AttachSoundFirst(pUnit, 1, pUnit);
    int nEvent = 0;
    switch (tTo.nMode)
    {
    case 0:
        nEvent = 0x80;
        break;
    case 1:
        nEvent = 0x200;
        break;
    case 2:
        nEvent = 0x2000;
        break;
    default:
        nEvent = 0x40;
        break;
    }
    sub_0000000140347120(UNITS_GetGame(pUnit), pUnit, pItem, 0, nEvent, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
    UNITS_RefreshInventory(pUnit);
    return true;
}
