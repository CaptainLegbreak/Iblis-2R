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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk0x000[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* pCursorItem;                      // 0x40
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_00000001402FA760(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId);   // 0x00000001402FA760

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
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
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
    return pUnit && pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : Keep(nullptr);
}

inline void ITEMS_GetSize(D2UnitStrc* pItem, unsigned char& nWidth, unsigned char& nHeight)
{
    if (pItem->dwUnitType != 4)
        return;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    if (!pRecord)
        return;
    nWidth = pRecord->nWidth;
    nHeight = pRecord->nHeight;
}

#pragma pack(push, 1)
struct Packet_1402FBE60
{
    unsigned char nClientId;                      // 0x00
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

// Client packet: puts the item on the cursor on another in a grid, which goes to the cursor.
// 0x00000001402FBE60
int sub_00000001402FBE60(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1402FBE60* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1402FBE60));
    Packet_1402FBE60 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    const int nItemId = tPacket.nItemId;
    const int nOtherId = tPacket.nOtherId;
    int aItemIds[2] = { nItemId, nOtherId };
    ItemPosition aFrom[2];
    SetGridPosition(aFrom[1], GetPacketPage(tPacket.nPage), MakePoint(tPacket.nOtherPoint));
    ItemPosition aTo[2];
    SetGridPosition(aTo[0], GetPacketPage(tPacket.nPage), MakePoint(tPacket.nPoint));
    aTo[1].nMode = 4;
    aTo[1].nPage = 0xFF;
    aTo[1].tPoint.X = 0;
    aTo[1].tPoint.Y = 0;
    aTo[1].nBodyLoc = 0;

    if (sub_00000001402FA760(pGame, pPlayer, nItemId, nOtherId))
        return 1;
    D2UnitStrc* pFirst = SUNIT_GetServerUnit(pGame, 4, nItemId);
    D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 4, nOtherId);
    if (pFirst && pOther)
    {
        unsigned char nWidth = 0;
        unsigned char nHeight = 0;
        unsigned char nOtherWidth = 0;
        unsigned char nOtherHeight = 0;
        ITEMS_GetSize(pFirst, nWidth, nHeight);
        ITEMS_GetSize(pOther, nOtherWidth, nOtherHeight);
        if (!nWidth || !nOtherWidth || !nHeight || !nOtherHeight)
            return 1;
        const int nOtherX = (unsigned short)tPacket.nOtherPoint;
        const int nX = (unsigned short)tPacket.nPoint;
        const int nOtherY = tPacket.nOtherPoint >> 16;
        const int nY = tPacket.nPoint >> 16;
        if (nOtherWidth + nOtherX <= nX || nWidth + nX < nOtherX || nOtherHeight + nOtherY <= nY || nHeight + nY < nOtherY)
            return 1;
    }
    if (!sub_00000001402D7E10(pPlayer, aFrom, aTo, aItemIds, 2))
        return 1;

    SendClearCursor(SUNIT_GetClient(pPlayer), pPlayer);
    D2UnitStrc* pTaken = SUNIT_GetServerUnit(pGame, 4, aItemIds[1]);
    ITEMS_SetItemFlag(pTaken, 0x4000, 0);
    ITEMS_SetPrevPage(pTaken, (unsigned char)aFrom[1].nPage);
    SUNIT_MoveItem(pGame, pPlayer, pTaken, 0x20, 4, aFrom[1]);
    ITEMS_SetPrevPage(pTaken, 0);
    D2UnitStrc* pPlaced = SUNIT_GetServerUnit(pGame, 4, aItemIds[0]);
    ITEMS_SetItemFlag(pPlaced, 0x4000, 0);
    SUNIT_MoveItem(pGame, pPlayer, pPlaced, 1, 2, aTo[0]);
    SUNIT_MoveItem(pGame, pPlayer, pTaken, 1, 0x100000, aTo[1]);
    sub_0000000140262540(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    return 0;
}
