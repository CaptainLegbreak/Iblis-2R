// iblis: std:c++17
#include <string.h>
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};
struct StaticPath_1402F5F30
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct DynamicPath_1402F5F30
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
        DynamicPath_1402F5F30* pDynamicPath;    // 0x038
        StaticPath_1402F5F30* pStaticPath;      // 0x038
    };
    char unk0x040[0x158 - 0x40];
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
    char unk0x0107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02

    __forceinline D2PathPointStrc() {}
    __forceinline D2PathPointStrc(const unsigned int& nCell) : X((unsigned short)nCell), Y((unsigned short)(nCell >> 16)) {}
    __forceinline D2PathPointStrc(int nX, int nY) : X((unsigned short)nX), Y((unsigned short)nY) {}
};
// One place an item can be: in a grid, on the body, in the belt or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPosition(int nItemPage, const D2PathPointStrc& tCell)
    {
        nMode = 0;
        nPage = nItemPage;
        tPoint = tCell;
        nBodyLoc = 0;
    }
    __forceinline ItemPosition(D2UnitStrc* pItem);
};
#pragma pack(push, 1)
struct Command_1402F5F30
{
    unsigned char nHeader;                  // 0x00
    int nItemId;                            // 0x01
    int nBoxId;                             // 0x05
    int nX;                                 // 0x09: where the item lies
    int nY;                                 // 0x0D
    unsigned int nBoxCell;                  // 0x11: where the box is in the player's inventory
    unsigned int nCell;                     // 0x15: where the item goes in the box
};
#pragma pack(pop)

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
D2UnitStrc* sub_0000000140243190(D2UnitStrc* pPlayer);   // 0x0000000140243190
int sub_00000001402275A0(D2UnitStrc* pUnit);   // 0x00000001402275A0
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_000000014023F460(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs the same object, seen through the types this unit names
bool sub_00000001402D0EA0(D2UnitStrc* pUnit, unsigned int nItemId, bool bArg3, int nArg4, bool bArg5, bool bArg6);   // 0x00000001402D0EA0
// iblis: differs the call tests al only, so the result is one byte

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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
__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline int UNITS_GetUnitId(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitId : -1; }
__forceinline int UNITS_GetMode(const D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
__forceinline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (UNITS_GetType(pItem) != 4)
        return nullptr;
    return pItem->pItemData;
}
__forceinline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetType(pItem) != 4)
        return 0xFF;
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (!pItemData)
        return 0xFF;
    return pItemData->nInvPage;
}
 __forceinline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetType(pItem) != 4)
        return 0;
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (!pItemData)
        return 0;
    return pItemData->nBodyLoc;
}
 __forceinline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = UNITS_GetMode(pItem);
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = (unsigned short)UNITS_GetXPosition(pItem);
    tPoint.Y = (unsigned short)UNITS_GetYPosition(pItem);
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}
__forceinline bool operator==(const ItemPosition& a, const ItemPosition& b)
{
    return a.nMode == b.nMode && a.nBodyLoc == b.nBodyLoc && a.nPage == b.nPage && a.tPoint.X == b.tPoint.X && a.tPoint.Y == b.tPoint.Y;
}
__forceinline bool operator!=(const ItemPosition& a, const ItemPosition& b) { return !(a == b); }

// Its verified body, in view as it was for the link: it leaves r8 alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}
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

// The player picks an item up from the ground into the box in their inventory: checks that the item, the box and the
// two places in the message are still where the client thinks they are.
// 0x00000001402F5F30
int sub_00000001402F5F30(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
    D2_ASSERT(nSize == sizeof(Command_1402F5F30));
    Command_1402F5F30 tCommand;
    memcpy(&tCommand, pMessage, nSize);
    D2ActiveRoomStrc** ppRooms = nullptr;
    unsigned int nRooms = 0;
    DUNGEON_GetAdjacentRooms(UNITS_GetRoom(pPlayer), &ppRooms, &nRooms);
    D2UnitStrc* pItem = nullptr;
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        for (D2UnitStrc* pUnit = DUNGEON_GetFirstUnit(ppRooms[i]); pUnit; pUnit = pUnit->pRoomNext)
        {
            if (UNITS_GetType(pUnit) == 4 && UNITS_GetUnitId(pUnit) == tCommand.nItemId)
                pItem = pUnit;
        }
    }
    if (!pItem)
        return 1;
    if (UNITS_GetXPosition(pItem) != tCommand.nX || UNITS_GetYPosition(pItem) != tCommand.nY)
        return 1;
    const unsigned int nDistance = sub_00000001402817F0(pPlayer, pItem);
    if (nDistance > 50)
        return 1;
    if (nDistance > 4 || UNITS_TestCollisionBetweenInteractingUnits(pPlayer, pItem, 0x804))
        return 4;
    D2UnitStrc* pBox = sub_0000000140243190(pPlayer);
    if (!pBox)
        return 1;
    D2UnitStrc* pNamed = SUNIT_GetServerUnit(pGame, 4, tCommand.nBoxId);
    if (!pNamed || pNamed != pBox)
        return 1;
    if (sub_00000001402275A0(pBox) != ' xob')
        return 1;
     
    if (ItemPosition(pBox) != ItemPosition(0, D2PathPointStrc(tCommand.nBoxCell)))
        return 1;
    const ItemPosition tTo = ItemPosition(3, D2PathPointStrc(tCommand.nCell));
    const int nGrid = sub_00000001402385C0(pPlayer, 3, pGame->nItemsTxtVersion != 1);
    int nX;
    int nY;
    void* pInventory = sub_0000000140236970(pPlayer);
    if (!sub_000000014023F460(pInventory, pItem, nGrid, &nX, &nY, 3) || ItemPosition(3, D2PathPointStrc(nX, nY)) != tTo)
        return 1;
    if (!sub_00000001402D0EA0(pPlayer, tCommand.nItemId, false, 4, true, true))
        return 1;
    return 0;
}
