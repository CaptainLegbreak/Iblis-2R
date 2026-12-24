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
struct Target_14035EB80;
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C, an item's
    char unk0x5D[0x93];
    Target_14035EB80* pClient;              // 0xF0, a player's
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
bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80
{
    int nId;                                // 0x00
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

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
struct Packet_140343660
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOwnerId;                           // 0x05
    unsigned int nPoint;                    // 0x09
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Packet42_140343660
{
    unsigned char nCommand;                 // 0x00
    unsigned char nType;                    // 0x01
    int nId;                                // 0x02
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline Target_14035EB80* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
        return pPlayer->pItemData->pClient;
    return nullptr;
}

inline int UNITS_GetType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->nUnitId;
}

__forceinline void SendCursorCleared(Target_14035EB80* pClient, D2UnitStrc* pUnit)
{
    Packet42_140343660 tMessage;
    tMessage.nCommand = 0x42;
    tMessage.nType = UNITS_GetType(pUnit);
    tMessage.nId = UNITS_GetId(pUnit);
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tMessage), reinterpret_cast<const char*>(&tMessage) + sizeof(tMessage) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
}

// Client packet: puts the item on the cursor into another player's stash (page 4).
// 0x0000000140343660
int sub_0000000140343660(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140343660* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140343660));
    Packet_140343660 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
    switch (sub_000000014033C780(nullptr /* never read; the original value isn't known */, pPlayer, pOwner, 0xFF, true))
    {
    case 1:
    case 2:
    case 4:
        return 1;
    }

    int nItemId = tPacket.nItemId;
    const D2PathPointStrc tPoint = MakePoint(tPacket.nPoint);
    {
        ItemPosition tTo;
        {
            ItemPosition tFrom;
            tTo.nMode = 0;
            tTo.nPage = 4;
            tTo.tPoint = tPoint;
            tTo.nBodyLoc = 0;
            if (!sub_0000000140321BF0(pPlayer, nullptr, &tFrom, nullptr, &nItemId, 0, 1, false))
                return 1;
            if (!sub_000000014031A990(pOwner, &tTo, &nItemId, 1, false))
            {
                D2_ASSERT(sub_000000014031A990(pPlayer, &tFrom, &nItemId, 1, false));
                return 1;
            }
        }

        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
        SendCursorCleared(SUNIT_GetClientFromPlayer(pPlayer), pPlayer);
        ITEMS_SetItemFlag(pItem, 0x4000, 0);
        SUNIT_MoveItem(pGame, pOwner, pItem, 1, 2, tTo);
        sub_00000001402AA2B0(pPlayer);
        SUNIT_SetUpdate(pPlayer);
        sub_00000001402AA2B0(pOwner);
        SUNIT_SetUpdate(pOwner);
        return 0;
    }
}
