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

    // On the cursor (0x140243430).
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
    char unk0x018[0x70];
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
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

bool sub_00000001402D7E10(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x00000001402D7E10
// iblis: differs the same object under the type this unit uses
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

int sub_00000001402F1B50(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x00000001402F1B50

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
struct Record_140214DE0
{
    char unk0x000[0x1BD];
    unsigned char b1BD;                     // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* pCursorItem;                      // 0x40
};
int sub_0000000140236280(D2UnitStrc* pUnit, D2UnitStrc* pItem, int* pBodyLoc);   // 0x0000000140236280
int sub_0000000140242B60(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pOther, int nBodyLoc, unsigned char nArg5);   // 0x0000000140242B60
int sub_0000000140240870(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pOther, int nArg4, int* pPoint, void* pArg6);   // 0x0000000140240870
int sub_00000001402F1CD0(D2UnitStrc* pFirst, D2UnitStrc* pSecond, const int* pItemIds, const ItemPosition* pFrom, const ItemPosition* pTo);   // 0x00000001402F1CD0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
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

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nPrevPage = nPage;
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
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_1402F9D80
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOtherId;                           // 0x05
    int nOwnerId;                           // 0x09
    unsigned int nFromPage;                 // 0x0D
    unsigned int nFromPoint;                // 0x11
    unsigned int nBodyLoc;                  // 0x15
    unsigned int nToPoint;                  // 0x19
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}

inline int GetPacketPage(unsigned int nPage)
{
    return nPage < 5 ? (int)nPage : 0xFF;
}

inline void SetGridPosition(ItemPosition& tPosition, int nPage, D2PathPointStrc tPoint)
{
    tPosition.nMode = 0;
    tPosition.nPage = nPage;
    tPosition.tPoint = tPoint;
    tPosition.nBodyLoc = 0;
}

inline void SetBodyPosition(ItemPosition& tPosition, int nBodyLoc)
{
    tPosition.nMode = 1;
    tPosition.nPage = 0xFF;
    tPosition.tPoint.X = (unsigned short)nBodyLoc;
    tPosition.tPoint.Y = 0;
    tPosition.nBodyLoc = nBodyLoc;
}

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

#pragma pack(push, 1)
struct ClearCursorPacket
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

// non-original: keeps the type in a full register, through a vector register that leaves no code.
__forceinline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

// non-original: keeps the test of the client, which the compiler would otherwise fold with that of the unit.
__forceinline D2ClientStrc* Keep(D2ClientStrc* pClient)
{
    return reinterpret_cast<D2ClientStrc*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<long long>(pClient))));
}

// Tells a client that the unit's cursor is empty.
inline void SendClearCursor(D2ClientStrc* pClient, D2UnitStrc* pUnit)
{
    ClearCursorPacket tPacket;
    tPacket.nCommand = 0x42;
    unsigned int nUnitId;
    if (!pUnit)
    {
        tPacket.nUnitType = 6;
        nUnitId = 0xFFFFFFFF;
    }
    else
    {
        const int nUnitType = Keep(pUnit->dwUnitType);
        tPacket.nUnitType = (unsigned char)nUnitType;
        nUnitId = pUnit->nUnitId;
    }
    tPacket.nUnitId = nUnitId;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
}

inline bool IsSamePosition(const ItemPosition& tFirst, const ItemPosition& tSecond)
{
    return tFirst.nMode == tSecond.nMode && tFirst.nBodyLoc == tSecond.nBodyLoc && tFirst.nPage == tSecond.nPage &&
           tFirst.tPoint.X == tSecond.tPoint.X && tFirst.tPoint.Y == tSecond.tPoint.Y;
}

// Client packet: takes a weapon from a page of the player or of someone they trade with, in exchange for what the other hand holds.
// 0x00000001402F9D80
int sub_00000001402F9D80(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1402F9D80* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1402F9D80));
    Packet_1402F9D80 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    int aItemIds[2] = { tPacket.nItemId, tPacket.nOtherId };
    ItemPosition aFrom[2];
    SetGridPosition(aFrom[0], GetPacketPage(tPacket.nFromPage), MakePoint(tPacket.nFromPoint));
    const int nBodyLoc = tPacket.nBodyLoc < 11 ? tPacket.nBodyLoc : 0;
    const int nOtherHand = nBodyLoc == 5 ? 4 : 5;
    SetBodyPosition(aFrom[1], nOtherHand);
    int nHand = nBodyLoc == 5 ? 5 : 4;
    ItemPosition aTo[2];
    SetBodyPosition(aTo[0], nHand);
    SetGridPosition(aTo[1], GetPacketPage(tPacket.nFromPage), MakePoint(tPacket.nToPoint));
    D2UnitStrc* pTrader = pPlayer;
    D2UnitStrc* pOwner = nullptr;
    if (tPacket.nOwnerId != -1)
    {
        pOwner = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
        if (pOwner)
        {
            switch (sub_00000001402F1B50(nullptr /* never read; the original value isn't known */, pPlayer, pOwner, aFrom[0].nPage, true))
            {
            case 1:
            case 2:
            case 3:
            case 4:
                return 1;
            }
            pTrader = pOwner;
        }
    }
    if (INVENTORY_GetCursorItem((Inventory*)sub_0000000140236970(pPlayer)))
        return 1;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, aItemIds[0]);
    D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 4, aItemIds[1]);
    if (!pItem || !pOther)
        return 1;
    if (sub_0000000140242B60(pPlayer, pItem, pOther, nHand, 0xFF))
        return 1;
    int nFreeLoc;
    if (!sub_0000000140236280(pPlayer, pItem, &nFreeLoc))
        return 1;
    const D2PathPointStrc tLoc = MakePoint(nFreeLoc);
    if (nHand != nFreeLoc || (unsigned short)nHand != tLoc.X)
        return 1;
    if (!sub_0000000140240870(pTrader, pItem, pOther, 0, &nHand, nullptr))
        return 1;
    const D2PathPointStrc tFreePoint = MakePoint(nHand);
    if ((unsigned short)tPacket.nToPoint != tFreePoint.X || (unsigned short)(tPacket.nToPoint >> 16) != tFreePoint.Y)
        return 1;
    if (pTrader == pOwner)
    {
        switch (sub_00000001402F1CD0(pPlayer, pOwner, aItemIds, aFrom, aTo))
        {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            return 1;
        }
    }
    else if (!sub_00000001402D7E10(pPlayer, aFrom, aTo, aItemIds, 2))
    {
        return 1;
    }

    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    ITEMS_SetItemFlag(pOther, 0x4000, 0);
    ITEMS_SetPrevPage(pItem, (unsigned char)aFrom[0].nPage);
    SUNIT_MoveItem(pGame, pTrader, pItem, 0x20, 4, aFrom[0]);
    ITEMS_SetPrevPage(pItem, 0);
    SUNIT_MoveItem(pGame, pPlayer, pItem, 1, 0x10000, aTo[0]);
    if (pTrader == pOwner)
        SendClearCursor(SUNIT_GetClient(pPlayer), pPlayer);
    SUNIT_MoveItem(pGame, pTrader, pOther, 1, 2, aTo[1]);
    sub_0000000140262540(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    if (pTrader == pOwner)
    {
        sub_0000000140262540(pOwner);
        SUNIT_SetUpdate(pOwner);
    }
    return 0;
}
