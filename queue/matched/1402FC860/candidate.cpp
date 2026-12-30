// The player transmutes what is in the box: checks the message's size against the number of items it lists, tries it, and
// when it has to wait queues a call that tries again once the wait is over.
// iblis: std:c++17
#include <cstring>
#include <new>
#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
struct ItemPosition;
ItemPosition* sub_0000000140243430(ItemPosition* pPosition);   // 0x0000000140243430
// iblis: differs the constructor of the same record under this unit's name for it
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPosition() { sub_0000000140243430(this); }
    __forceinline ItemPosition(int nItemPage, D2PathPointStrc tCell)
    {
        nMode = 0;
        nPage = nItemPage;
        tPoint = tCell;
        nBodyLoc = 0;
    }
};
#pragma pack(push, 1)
struct D2BoxItemStrc
{
    int nItem;                              // 0x00
    unsigned char nCell;                    // 0x04
};
struct D2TransmuteStrc
{
    unsigned char nCmd;                     // 0x00
    int nBox;                               // 0x01
    unsigned char nPage;                    // 0x05
    unsigned char nCell;                    // 0x06
    unsigned char nLast;                    // 0x07
    D2BoxItemStrc atItems[256];             // 0x08

    ~D2TransmuteStrc() {}
};
#pragma pack(pop)
struct D2UnitStrc;
struct D2ItemDataStrc
{
    char aUnk00[0x55];
    unsigned char nInvPage;                 // 0x55
    char aUnk56[0x5A];
    D2UnitStrc* pNextItem;                  // 0xB0
};
struct D2StatListExStrc
{
    char aUnk000[0x1C];
    int dwFlags;                            // 0x1C
    char aUnk020[0xAF0 - 0x20];
    unsigned int aStates[16];               // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char aUnk018[0x70];
    D2StatListExStrc* stats;          // 0x088
    char aUnk090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char aUnk12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char aUnk160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char aUnk04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char aUnk18[0x28];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2GameStrc
{
    char aUnk0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char aUnk0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char aUnk3630[0x21D0];
    unsigned long long nLastSaveTicks;      // 0x5800
};
struct CubeMain_1402FC380
{
    char aData[0x158];
};
struct D2DataTablesStrc
{
    char aUnk0000[0x298];
    int nFlagCount;                         // 0x0298
    char aUnk029C[0x12D4];
    CubeMain_1402FC380* pCubeMain;          // 0x1570
    unsigned long long nCubeMain;           // 0x1578
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct RecipeItems_1402FC380
{
    D2UnitStrc* pItem0;                     // 0x00
    D2UnitStrc* pItem1;                     // 0x08
    D2UnitStrc* pItem2;                     // 0x10
    D2UnitStrc* pItem3;                     // 0x18
    D2UnitStrc* pItem4;                     // 0x20
    D2UnitStrc* pItem5;                     // 0x28
    unsigned long long nItems;              // 0x30
};
struct OptionalInt_140C567B0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140C567B0() {}
    ~OptionalInt_140C567B0() {}
};
struct Game;
void sub_00000001402C9DD0(Game* pGame);   // 0x00000001402C9DD0
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_00000001402275A0(D2UnitStrc* pUnit);   // 0x00000001402275A0
bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
// iblis: differs the same object under the type this unit uses
bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, unsigned long long nItems, bool bArg5);   // 0x00000001402D13C0
// iblis: differs the same object under the type this unit uses; the count is 64 bits wide in the image (mov r9, rbx)
OptionalInt_140C567B0* sub_00000001403C1B20(OptionalInt_140C567B0* pResult, D2GameStrc* pGame, D2UnitStrc* pPlayer, RecipeItems_1402FC380* pItems);   // 0x00000001403C1B20
void PLRTRADE_CreateCubeOutputs(D2GameStrc* pGame, D2UnitStrc* pPlayer, CubeMain_1402FC380* pRecipe, RecipeItems_1402FC380* pItems);   // 0x00000001403BFAA0

static __forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
static __forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
static __forceinline int UNITS_GetMode(const D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
static __forceinline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 1:
        switch (pUnit->mode)
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (pUnit->mode)
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}
// 0x140255660, inlined by the link.
static __forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState < 0)
        return false;
    if (nState >= DATATBLS_GetDataTables(pUnit->tableIndex)->nFlagCount)
        return false;
    D2StatListExStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0 || nState >= 0x1FF)
        return false;
    return (pStats->aStates[nState >> 5] & (1u << (nState & 31))) != 0;
}
static __forceinline D2InventoryStrc* INVENTORY_Check(void* p)
{
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(p);
    if (!pInventory || pInventory->dwSignature != 0x01020304)
        return nullptr;
    return pInventory;
}
static __forceinline D2UnitStrc* INVENTORY_GetCursorItem(void* p)
{
    D2InventoryStrc* pInventory = INVENTORY_Check(p);
    return pInventory ? pInventory->pCursorItem : nullptr;
}
static __forceinline D2UnitStrc* INVENTORY_GetFirstItem(void* p)
{
    D2InventoryStrc* pInventory = INVENTORY_Check(p);
    return pInventory ? pInventory->pFirstItem : nullptr;
}
static __forceinline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return pItem->pItemData;
}
struct D2ItemLinkStrc
{
    char aUnk00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
static __forceinline D2ItemLinkStrc* ITEMS_GetLink(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return reinterpret_cast<D2ItemLinkStrc*>(reinterpret_cast<char*>(pItem->pItemData) + 0xA0);
    return nullptr;
}
static __forceinline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pInvList)
{
    if (!pInvList)
        return nullptr;
    D2UnitStrc* pItem = pInvList;
    if (UNITS_GetType(pItem) != 4)
        return nullptr;
    D2ItemLinkStrc* pLink = ITEMS_GetLink(pItem);
    if (!pLink)
        return nullptr;
    return pLink->pNextItem;
}
static __forceinline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetType(pItem) != 4)
        return 0xFF;
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (!pItemData)
        return 0xFF;
    return pItemData->nInvPage;
}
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
static __forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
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
static __forceinline D2PathPointStrc MakeCell(unsigned char nCell)
{
    D2PathPointStrc tCell;
    tCell.X = static_cast<unsigned short>(nCell % 16);
    tCell.Y = static_cast<unsigned short>(nCell / 16);
    return tCell;
}
static __forceinline int MakePage(unsigned int nPage) { return nPage < 5 ? nPage : 0xFF; }
static __forceinline bool IsBefore(const ItemPosition& a, const ItemPosition& b)
{
    return a.tPoint.Y == b.tPoint.Y ? a.tPoint.X < b.tPoint.X : a.tPoint.Y < b.tPoint.Y;
}

// The verified body of 0x00000001402FC380, in view as it was for the link: it keeps none of the addresses it gets.
// 0x00000001402FC380
static __declspec(noinline) int sub_00000001402FC380(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData, bool bFlag)
{
    const D2TransmuteStrc* pCommand = static_cast<const D2TransmuteStrc*>(pData);
    int aItemIds[257];
    ItemPosition aPositions[257];
    // non-original: held in a one-member struct, which gives the original's register choice
    struct { unsigned long long n; } tItemCount;
    tItemCount.n = 0;
    if (UNITS_IsDead(pPlayer) || STATES_CheckState(pPlayer, 54) || INVENTORY_GetCursorItem(sub_0000000140236970(pPlayer)))
        return 1;
    const unsigned long long nCount = static_cast<unsigned long long>(pCommand->nLast) + 1;
    for (; tItemCount.n < nCount; tItemCount.n++)
    {
        aPositions[tItemCount.n] = ItemPosition(3, MakeCell(pCommand->atItems[tItemCount.n].nCell));
        aItemIds[tItemCount.n] = pCommand->atItems[tItemCount.n].nItem;
        if (tItemCount.n && !IsBefore(aPositions[tItemCount.n - 1], aPositions[tItemCount.n]))
            return 1;
    }
    unsigned long long nInBox = 0;
    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(sub_0000000140236970(pPlayer)); pItem; pItem = INVENTORY_GetNextItem(pItem))
    {
        if (UNITS_GetMode(pItem) == 0 && ITEMS_GetInvPage(pItem) == 3)
            nInBox++;
    }
    if (nInBox != tItemCount.n)
        return 1;
    aPositions[tItemCount.n] = ItemPosition(MakePage(pCommand->nPage), MakeCell(pCommand->nCell));
    aItemIds[tItemCount.n] = pCommand->nBox;
    if (!sub_00000001402D8700(pPlayer, aPositions, nullptr, aItemIds, nullptr, tItemCount.n + 1, 0, false))
        return 1;
    if (sub_00000001402275A0(SUNIT_GetServerUnit(pGame, 4, pCommand->nBox)) != ' xob')
        return 1;
    RecipeItems_1402FC380 tItems;
    OptionalInt_140C567B0 tRecipe;
    sub_00000001403C1B20(&tRecipe, pGame, pPlayer, &tItems);
    if (!tRecipe.bHasValue)
        return 1;
    if (!bFlag)
    {
        if (!sub_00000001402D8700(pPlayer, nullptr, aPositions, nullptr, aItemIds, 0, tItemCount.n, false))
            return 1;
        sub_00000001402C9DD0(reinterpret_cast<Game*>(pGame));
        pGame->nLastSaveTicks = GetTickCount64();
        const bool bAdded = sub_00000001402D13C0(pPlayer, aPositions, aItemIds, tItemCount.n, false);
        D2_ASSERT(bAdded);
        return 4;
    }
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nVersion);
    const int nRecipe = tRecipe.nValue;
    D2_ASSERT(static_cast<unsigned long long>(nRecipe) < pDataTables->nCubeMain);
    PLRTRADE_CreateCubeOutputs(pGame, pPlayer, &pDataTables->pCubeMain[nRecipe], &tItems);
    return 0;
}


// What the waiting call keeps.
struct Transmute_1402FC860
{
    int nPlayerGUID;                        // 0x00
    D2GameStrc* pGame;                      // 0x08
    D2TransmuteStrc tCommand;               // 0x10
};
extern void* g_0000000141645DC8[];   // 0x0000000141645DC8
template <class T> struct Holder_1402FC860
{
    void** pVtbl;                           // 0x000
    T tCall;                                // 0x008

    __forceinline Holder_1402FC860(const T& t) : tCall(t) { pVtbl = g_0000000141645DC8; }
};
// A callable: in the object itself, or on the heap with the low bit of the pointer set.
struct Function_1402FC860
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline Function_1402FC860(T t)
    {
        nTagged = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(Holder_1402FC860<T>), 16);
        if (pWhere != this)
            nTagged = reinterpret_cast<unsigned long long>(pWhere) | 1;
        new (pWhere) Holder_1402FC860<T>(t);
    }
};
// The arguments of one half of an entry, passed on by reference.
template <class T> struct Forwarded
{
    T&& t;

    __forceinline Forwarded(T&& a) : t(static_cast<T&&>(a)) {}
};
struct Entry_1402FC860
{
    unsigned long long nId;                 // 0x00
    Function_1402FC860 tCall;               // 0x08

    template <class A, class B> __forceinline Entry_1402FC860(Forwarded<A>& a, Forwarded<B>& b) : nId(static_cast<A&&>(a.t)), tCall(static_cast<B&&>(b.t)) {}
};
struct Link_1402FC860
{
    Link_1402FC860* pNext;                  // 0x00
    Link_1402FC860* pPrev;                  // 0x08
};
struct Waiting_1402FC860 : Link_1402FC860
{
    Entry_1402FC860 tEntry;                 // 0x10

    template <class A, class B> __forceinline Waiting_1402FC860(Forwarded<A>&& a, Forwarded<B>&& b) : tEntry(a, b) {}
};
struct WaitList_1402FC860 : Link_1402FC860
{
    unsigned long long nCount;              // 0x10

    template <class A, class B> __forceinline void EmplaceFront(Forwarded<A>&& a, Forwarded<B>&& b)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Waiting_1402FC860* pNode = new (pfnAllocate(pAllocator, sizeof(Waiting_1402FC860), 16)) Waiting_1402FC860(static_cast<Forwarded<A>&&>(a), static_cast<Forwarded<B>&&>(b));
        pNode->pNext = pNext;
        pNode->pPrev = this;
        pNext = pNode;
        pNode->pNext->pPrev = pNode;
        ++nCount;
    }
};
struct IService_1402FC860
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual unsigned long long GetPending();   // 0x70
};
struct Game_1402FC860
{
    char aUnk00000[0x5808];
    WaitList_1402FC860 tWaiting;            // 0x05808
    char aUnk05820[0x122E8];
    IService_1402FC860* pService;           // 0x17B08
};
static __forceinline unsigned int UNITS_GetId(const D2UnitStrc* pUnit)
{
    unsigned int nId = 0xFFFFFFFF;
    if (pUnit)
        nId = pUnit->dwUnitId;
    return nId;
}

template <class T> static __forceinline Forwarded<T> Forward(T&& t) { return Forwarded<T>(static_cast<T&&>(t)); }
// 0x00000001402FC860
int sub_00000001402FC860(Game_1402FC860* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
    D2TransmuteStrc tCommand = {};
    const unsigned long long nLength = nSize;
    D2_ASSERT(nLength <= sizeof(tCommand) && nLength >= 8);
    memcpy(&tCommand, pMessage, nLength);
    D2_ASSERT(nLength == (static_cast<unsigned long long>(tCommand.nLast) + 1) * sizeof(D2BoxItemStrc) + 8);
    const unsigned long long nPending = pGame->pService->GetPending();
    const int nResult = sub_00000001402FC380(reinterpret_cast<D2GameStrc*>(pGame), pPlayer, &tCommand, false);
    if (nResult != 4)
        return nResult;
    WaitList_1402FC860& tWaiting = pGame->tWaiting;
    Transmute_1402FC860 tCall{ UNITS_GetId(pPlayer), reinterpret_cast<D2GameStrc*>(pGame), tCommand };
    tWaiting.EmplaceFront(Forwarded<const unsigned long long&>(nPending), Forward(static_cast<Transmute_1402FC860&&>(tCall)));
    return 0;
}
