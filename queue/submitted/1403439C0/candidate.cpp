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
    char unk0x0000[0x2230];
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

int sub_000000014033C780(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x000000014033C780
bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x0000000140321BF0
// iblis: differs the same object under the type this unit uses
bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990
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
struct Packet_1403439C0
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOwnerId;                           // 0x05
    unsigned int nPoint;                    // 0x09
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

// Client packet: takes an item from another player's stash (page 4) onto the cursor.
// 0x00000001403439C0
int sub_00000001403439C0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1403439C0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1403439C0));
    Packet_1403439C0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
    switch (sub_000000014033C780(nullptr /* never read; the original value isn't known */, pPlayer, pOwner, 0xFF, false))
    {
    case 1:
    case 4:
        return 1;
    }

    int nItemId = tPacket.nItemId;
    const D2PathPointStrc tPoint = MakePoint(tPacket.nPoint);
    {
        ItemPosition tFrom;
        tFrom.nMode = 0;
        tFrom.nPage = 4;
        tFrom.tPoint = tPoint;
        tFrom.nBodyLoc = 0;
        ItemPosition tTo;
        if (!sub_0000000140321BF0(pOwner, nullptr, &tFrom, nullptr, &nItemId, 0, 1, false))
            return 1;
        if (!sub_000000014031A990(pPlayer, &tTo, &nItemId, 1, false))
        {
            D2_ASSERT(sub_000000014031A990(pOwner, &tFrom, &nItemId, 1, false));
            return 1;
        }

        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
        ITEMS_SetPrevPage(pItem, (unsigned char)tFrom.nPage);
        SUNIT_MoveItem(pGame, pOwner, pItem, 0x20, 4, tFrom);
        ITEMS_SetPrevPage(pItem, 0);
        SUNIT_MoveItem(pGame, pPlayer, pItem, 0, 0x100000, tTo);
        sub_00000001402AA2B0(pPlayer);
        SUNIT_SetUpdate(pPlayer);
        sub_00000001402AA2B0(pOwner);
        SUNIT_SetUpdate(pOwner);
        return 0;
    }
}
