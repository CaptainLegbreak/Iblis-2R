#include "D2Assert.h"
#include <emmintrin.h>
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    ItemPosition();   // 0x000000014028A520

    ItemPosition(int nItemPage, unsigned short nX, unsigned short nY)
    {
        // non-original: an empty loop that leaves no code; both halves of the point are read before the place is written.
        for (int nOnce = 1; nOnce; --nOnce) {}
        nMode = 0;
        nPage = nItemPage;
        tPoint.X = nX;
        tPoint.Y = nY;
        nBodyLoc = 0;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0x02];
    int nSocketPosition;                    // 0x58
    unsigned char nPrevPage;                // 0x5C
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2ClientStrc
{
    int nClientId;                                // 0x00
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct Coordinates
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    char unk0x08[0x08];
    Coordinates tStatic;                    // 0x10
};
struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x010
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    char unk0x018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x98];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x1D];
    int bExpansion;                         // 0x0124
    char unk0x0128[0x2108];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x00000001403923A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

int sub_000000014033C780(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x000000014033C780
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x0000000140321BF0
// iblis: differs the same object under the type this unit uses
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990
// iblis: differs the same object under the type this unit uses

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct Record_14025BCE0
{
    char unk0x000[0x1BD];
    unsigned char b1BD;                     // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* cursor;                      // 0x40
};
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void sub_000000014027E470(D2UnitStrc* pUnit, int nX);   // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc* pUnit, int nY);   // 0x000000014027E4E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given.
__declspec(noalias) D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coordinates* pResult, Coordinates* pOriginal, int nSize, unsigned int nMask, unsigned int nSecondMask, int nArg7, int nArg8, int nArg9);   // 0x00000001402ACDB0
// iblis: differs the same object under the type this unit uses
void sub_0000000140330740(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140330740
void sub_000000014032D2F0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032D2F0
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x000000014027F560
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_0000000140286420(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x0000000140286420
// iblis: differs the same object under the type this unit uses

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_00000001403923A0(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_1403557E0
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOwnerId;                           // 0x05
    unsigned int nToPoint;                  // 0x09
    unsigned char nToPage;                  // 0x0D
    char unk0x0E[0x13];                     // 0x0E
};
#pragma pack(pop)

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}

inline int GetPacketPage(unsigned int nPage)
{
    return nPage < 5 ? (int)nPage : 0xFF;
}

inline void UNITS_GetCoordinates(D2UnitStrc* pUnit, Coordinates* pResult)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pResult = pUnit->pDynamicPath->tStatic;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pResult->nX = pUnit->pDynamicPath->nX;
            pResult->nY = pUnit->pDynamicPath->nY;
        }
        else
        {
            pResult->nX = 0;
            pResult->nY = 0;
        }
        break;
    }
}

// A free place near the original one, or no room.
inline D2ActiveRoomStrc* FindDropSpace(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, Coordinates* pOriginal, Coordinates* pResult)
{
    const int nSize = pGame->bExpansion == 0 ? 1 : 3;
    const int nX = pOriginal->nX + 2;
    const int nY = pOriginal->nY + 3;
    if (COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        pResult->nX = nX;
        pResult->nY = nY;
    }
    else
    {
        *pResult = *pOriginal;
    }
    return FreeCoordinatesImpl(pRoom, pResult, pOriginal, nSize, 0x3E01, 0x801, 1, 50, 1);
}

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nPage;
}

inline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nBodyLoc = nBodyLoc;
}

inline void ITEMS_SetSocketPosition(D2UnitStrc* pItem, int nPosition)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nSocketPosition = nPosition;
}

// Reads the place of the item and of what is in its sockets out of the packet.
bool sub_0000000140358850(D2UnitStrc* pPlayer, const void* pPacket, unsigned long long* pItemCount, int* pItemIds, ItemPosition* pFrom, ItemPosition* pTo);   // 0x0000000140358850

struct ItemList_1403557E0
{
    unsigned long long nCount;              // 0x00
    int aItemIds[4];                        // 0x08
};

// non-original: a way through a vector register that leaves no code; it keeps the compiler from folding the value into its use.
__forceinline unsigned long long Keep64(unsigned long long n)
{
    return (unsigned long long)_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)n));
}

// Client packet: takes an item out of a socket, onto a page or, with no page, on the ground, and moves the ones that stay.
// 0x00000001403557E0
int sub_00000001403557E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1403557E0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1403557E0));
    Packet_1403557E0 aPackets[1];
    memcpy(aPackets, pPacket, nSize);
    const Packet_1403557E0& tPacket = aPackets[0];
    ItemList_1403557E0 tItems;
    tItems.nCount = 0;
    ItemPosition aFrom[4];
    alignas(16) ItemPosition aTo[4];
    const int nPage = GetPacketPage(tPacket.nToPage);
    D2UnitStrc* pSource = pPlayer;
    D2UnitStrc* pOwner = nullptr;
    if (tPacket.nOwnerId != -1)
    {
        pOwner = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
        if (pOwner)
        {
            switch (sub_000000014033C780(nullptr /* never read; the original value isn't known */, pPlayer, pOwner, nPage, true))
            {
            case 1:
            case 2:
            case 3:
            case 4:
                return 1;
            }
            pSource = pOwner;
        }
    }
    if (INVENTORY_GetCursorItem((Inventory*)sub_000000014027D6D0(pPlayer)))
        return 1;
    if (!sub_0000000140358850(pPlayer, &tPacket, &tItems.nCount, tItems.aItemIds, aFrom, aTo))
        return 1;

    aTo[0] = ItemPosition(nPage, (unsigned short)tPacket.nToPoint, (unsigned short)(tPacket.nToPoint >> 16));
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tItems.aItemIds[0]);
    if (!pItem)
        return 1;
    if (nPage != 0xFF)
    {
        const int nGrid = sub_000000014027F560(pSource, (unsigned char)nPage, pGame->nVersion != 1);
        const unsigned char nToPage = (unsigned char)aTo[0].nPage;
        int nY;
        int nX;
        void* pInventory = sub_000000014027D6D0(pSource);
        if (!sub_0000000140286420(pInventory, pItem, nGrid, &nX, &nY, nToPage))
            return 1;
        if (aTo[0].nMode != 0 || aTo[0].nBodyLoc != 0 || aTo[0].tPoint.X != (unsigned short)nX || aTo[0].tPoint.Y != (unsigned short)nY)
            return 1;
    }

    unsigned long long nFirst;
    ItemPosition* pFrom;
    ItemPosition* pTo;
    int* pItemIds;
    if (pSource == pOwner)
    {
        if (!sub_0000000140321BF0(pPlayer, nullptr, aFrom, nullptr, tItems.aItemIds, 0, 1, false))
            return 1;
        if (!sub_000000014031A990(pOwner, aTo, tItems.aItemIds, 1, false))
        {
            D2_ASSERT(sub_000000014031A990(pPlayer, aFrom, tItems.aItemIds, 1, false));
            return 1;
        }
        pTo = &aTo[1];
        nFirst = 1;
        pFrom = &aFrom[1];
        pItemIds = &tItems.aItemIds[1];
    }
    else if (nPage == 0xFF)
    {
        if (!sub_0000000140321BF0(pPlayer, nullptr, aFrom, nullptr, tItems.aItemIds, 0, 1, false))
            return 1;
        pTo = &aTo[1];
        nFirst = 1;
        pFrom = &aFrom[1];
        pItemIds = &tItems.aItemIds[1];
    }
    else
    {
        pTo = aTo;
        nFirst = 0;
        pFrom = aFrom;
        pItemIds = tItems.aItemIds;
    }
    if (!sub_0000000140321300(pPlayer, pFrom, pTo, pItemIds, tItems.nCount - nFirst))
        return 1;

    const D2PathPointStrc tFromPoint = aFrom[0].tPoint;
    const int nSocketPosition = tFromPoint.X;
    D2ItemDataStrc* pItemData = pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
    if (pItemData)
        pItemData->nSocketPosition = nSocketPosition;
    sub_00000001403923A0(pGame, pPlayer, pItem, 0x20, 0x800, aTo[0].nMode, aTo[0].nPage, aTo[0].nBodyLoc, aFrom[0].tPoint);
    ITEMS_SetSocketPosition(pItem, 0);
    if (nPage == 0xFF)
    {
        ITEMS_SetInvPage(pItem, (unsigned char)nPage);
        ITEMS_SetBodyLoc(pItem, 0);
        UNITS_ChangeAnimMode(pItem, 3);
        sub_000000014027E470(pItem, 0);
        sub_000000014027E4E0(pItem, 0);

        Coordinates tResult;
        Coordinates tOriginal;
        UNITS_GetCoordinates(pPlayer, &tOriginal);
        D2ActiveRoomStrc* pRoom = FindDropSpace(pGame, UNITS_GetRoom(pPlayer), &tOriginal, &tResult);
        if (pRoom)
            sub_0000000140330740(pGame, pPlayer, pItem, pRoom, tResult.nX, tResult.nY);
        else
            sub_000000014032D2F0(pGame, pItem);
    }
    else
    {
        SUNIT_MoveItem(pGame, pSource, pItem, 1, 2, aTo[0]);
    }

    const unsigned long long nItemCount = Keep64(tItems.nCount);
    for (unsigned long long i = 1; i < nItemCount; ++i)
    {
        D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 4, tItems.aItemIds[i]);
        if (pOther)
        {
            ITEMS_SetItemFlag(pOther, 0x400, 1);
            ITEMS_SetItemFlag(pOther, 0x4000, 0);
        }
        SUNIT_MoveItem(pGame, pPlayer, pOther, 1, 0, aTo[i]);
    }

    sub_00000001402AA2B0(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    if (pSource == pOwner)
    {
        sub_00000001402AA2B0(pOwner);
        SUNIT_SetUpdate(pOwner);
    }
    return 0;
}
