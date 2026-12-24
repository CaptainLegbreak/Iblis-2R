#include "D2Assert.h"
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

    // On the cursor (0x14028A520).
    ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x110];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x00000001403923A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

int sub_00000001403459D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId);   // 0x00000001403459D0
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
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    D2ItemDataStrc* pItemData = pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
    if (pItemData)
        pItemData->nPrevPage = nPage;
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
struct Packet_14034DC10
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOtherId;                           // 0x05
    unsigned int nPage;                     // 0x09
    unsigned int nOtherPoint;               // 0x0D
    unsigned int nPoint;                    // 0x11
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

// Client packet: puts the item on the cursor into page 3, on the square it would be given, in exchange for another.
// 0x000000014034DC10
int sub_000000014034DC10(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_14034DC10* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034DC10));
    Packet_14034DC10 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    const int nItemId = tPacket.nItemId;
    const int nOtherId = tPacket.nOtherId;
    int aItemIds[2] = { nItemId, nOtherId };
    ItemPosition aFrom[2];
    const unsigned short nOtherX = (unsigned short)tPacket.nOtherPoint;
    const unsigned short nOtherY = (unsigned short)(tPacket.nOtherPoint >> 16);
    const int nPage = tPacket.nPage < 5 ? (int)tPacket.nPage : 0xFF;
    aFrom[1].nMode = 0;
    aFrom[1].nPage = nPage;
    aFrom[1].tPoint.X = nOtherX;
    aFrom[1].tPoint.Y = nOtherY;
    aFrom[1].nBodyLoc = 0;
    ItemPosition aTo[2];
    aTo[0].nMode = 0;
    aTo[0].nPage = 3;
    aTo[0].tPoint = MakePoint(tPacket.nPoint);
    aTo[0].nBodyLoc = 0;
    aTo[1].nMode = 0;
    aTo[1].nPage = nPage;
    aTo[1].tPoint.X = nOtherX;
    aTo[1].tPoint.Y = nOtherY;
    aTo[1].nBodyLoc = 0;

    if (sub_00000001403459D0(pGame, pPlayer, nItemId, nOtherId) != 4)
        return 1;
    int nX;
    int nY;
    const int nGrid = sub_000000014027F560(pPlayer, 3, pGame->nVersion != 1);
    D2UnitStrc* pFirst = SUNIT_GetServerUnit(pGame, 4, nItemId);
    void* pInventory = sub_000000014027D6D0(pPlayer);
    if (!sub_0000000140286420(pInventory, pFirst, nGrid, &nX, &nY, 3))
        return 1;
    if ((unsigned short)nX != (unsigned short)tPacket.nPoint || (unsigned short)nY != (unsigned short)(tPacket.nPoint >> 16))
        return 1;
    if (!sub_0000000140321300(pPlayer, aFrom, aTo, aItemIds, 2))
        return 1;

    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, aItemIds[0]);
    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    SUNIT_MoveItem(pGame, pPlayer, pItem, 1, 2, aTo[0]);
    sub_00000001402AA2B0(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    return 0;
}
