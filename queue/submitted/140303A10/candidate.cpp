// Runs a player's request to move an item and, when it has to wait, queues a call that tries again once the wait is over.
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
// One place an item can be: in a grid, on the body, in the belt or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPosition() { nMode = 4; nPage = 0xFF; tPoint.X = 0; tPoint.Y = 0; nBodyLoc = 0; }
    __forceinline ItemPosition(int nItemMode, int nItemPage, D2PathPointStrc tCell, int nLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint = tCell;
        nBodyLoc = nLoc;
    }
};
__forceinline D2PathPointStrc MakePoint(unsigned short X, unsigned short Y) { D2PathPointStrc t; t.X = X; t.Y = Y; return t; }
#pragma pack(push, 1)
struct Command_140303A10
{
    unsigned char nHeader;                  // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int nItemId;                            // 0x09
    D2PathPointStrc tFrom;                  // 0x0D
    D2PathPointStrc tTo;                    // 0x11
    unsigned char nFromPage;                // 0x15
    unsigned char nKind;                    // 0x16
    unsigned char nFlags;                   // 0x17
};
#pragma pack(pop)
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
static __forceinline int MakePage(unsigned int nPage) { return nPage < 5 ? nPage : 0xFF; }
// What the waiting call keeps.
struct Game_140303A10;
struct Retry_140303A10
{
    unsigned int nPlayerGUID;                        // 0x00
    Game_140303A10* pGame;                  // 0x08
    Command_140303A10 tCommand;             // 0x10
    ItemPosition tTo;                       // 0x28
};
extern void* g_0000000141645D18[];   // 0x0000000141645D18
template <class T> struct Holder_140303A10
{
    void** pVtbl;                           // 0x000
    T tCall;                                // 0x008

    __forceinline Holder_140303A10(const T& t) : tCall(t) { pVtbl = g_0000000141645D18; }
};
// A callable: in the object itself, or on the heap with the low bit of the pointer set.
struct Function_140303A10
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline Function_140303A10(T t)
    {
        nTagged = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(Holder_140303A10<T>), 16);
        if (pWhere != this)
            nTagged = reinterpret_cast<unsigned long long>(pWhere) | 1;
        new (static_cast<char*>(pWhere) + 8) T(t);
        *static_cast<void***>(pWhere) = g_0000000141645D18;
    }
};
// The arguments of one half of an entry, passed on by reference.
template <class T> struct Forwarded
{
    T&& t;

    __forceinline Forwarded(T&& a) : t(static_cast<T&&>(a)) {}
};
struct Entry_140303A10
{
    unsigned long long nId;                 // 0x00
    Function_140303A10 tCall;               // 0x08

    template <class A, class B> __forceinline Entry_140303A10(Forwarded<A>& a, Forwarded<B>& b) : nId(static_cast<A&&>(a.t)), tCall(static_cast<B&&>(b.t)) {}
};
struct Link_140303A10
{
    Link_140303A10* pNext;                  // 0x00
    Link_140303A10* pPrev;                  // 0x08
};
struct Waiting_140303A10 : Link_140303A10
{
    Entry_140303A10 tEntry;                 // 0x10

    template <class A, class B> __forceinline Waiting_140303A10(Forwarded<A>&& a, Forwarded<B>&& b) : tEntry(a, b) {}
};
struct WaitList_140303A10 : Link_140303A10
{
    unsigned long long nCount;              // 0x10

    template <class A, class B> __forceinline void EmplaceFront(Forwarded<A>&& a, Forwarded<B>&& b)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Waiting_140303A10* pNode = new (pfnAllocate(pAllocator, sizeof(Waiting_140303A10), 16)) Waiting_140303A10(static_cast<Forwarded<A>&&>(a), static_cast<Forwarded<B>&&>(b));
        pNode->pNext = pNext;
        pNode->pPrev = this;
        pNext = pNode;
        pNode->pNext->pPrev = pNode;
        ++nCount;
    }
};
struct IService_140303A10
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual unsigned long long GetPending();   // 0x70
};
struct Game_140303A10
{
    char aUnk00000[0x5808];
    WaitList_140303A10 tWaiting;            // 0x05808
    char aUnk05820[0x122E8];
    IService_140303A10* pService;           // 0x17B08
};
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};
void sub_000000014030CBA0(Holder* pHolder);   // 0x000000014030CBA0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int sub_0000000140372E40(Game_140303A10* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nArg4, int nPage, D2PathPointStrc tFrom, ItemPosition tTo, int nArg8, bool bArg9, bool bArg10, bool bArg11);   // 0x0000000140372E40
// Tells the player's client their gold again when they leave with the request refused.
struct GoldGuard
{
    Holder t;                               // 0x00

    GoldGuard(D2UnitStrc*& pUnit) { t.ppUnit = &pUnit; t.bChanged = true; }
    ~GoldGuard() { sub_000000014030CBA0(&t); }
};
static __forceinline unsigned int UNITS_GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwUnitId;
}

static __forceinline void ReadCommand(Command_140303A10* pCommand, const void* pMessage, int nSize) { memcpy(pCommand, pMessage, nSize); }
template <class T> static __forceinline Forwarded<T> Forward(T&& t) { return Forwarded<T>(static_cast<T&&>(t)); }
// 0x0000000140303A10
int sub_0000000140303A10(Game_140303A10* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
     
    D2_ASSERT(nSize == sizeof(Command_140303A10));
    Command_140303A10 tStorage;
    memcpy(&tStorage, pMessage, nSize);
    const Command_140303A10& tCommand = tStorage;
    GoldGuard tGuard(pPlayer);
    ItemPosition tTo;
    const unsigned char nKind = tCommand.nKind;
    if (nKind == 0)
    {
        tTo = ItemPosition(0, 0, MakePoint(tCommand.tTo.X, tCommand.tTo.Y), 0);
    }
    else if (nKind == 2)
    {
        tTo = ItemPosition(2, 0xFF, MakePoint(tCommand.tTo.X, 0), 0);
    }
    else if (nKind == 1)
    {
        tTo.nMode = 1;
        tTo.tPoint.X = tCommand.tTo.X;
        tTo.nBodyLoc = tCommand.tTo.X;
    }
    else if (nKind != 4)
        return 1;
    tGuard.t.bChanged = false;
    const unsigned long long nPending = pGame->pService->GetPending();
     
    const int nResult = sub_0000000140372E40(pGame, pPlayer, sub_0000000140377F60(pPlayer, tCommand.nItemId), tCommand.n05, MakePage(tCommand.nFromPage), MakePoint(tCommand.tFrom.X, tCommand.tFrom.Y), tTo, tCommand.n01, tCommand.nFlags & 1, (tCommand.nFlags >> 1) & 1, false);
    if (nResult != 4)
        return nResult;
    WaitList_140303A10& tWaiting = pGame->tWaiting;
    Retry_140303A10 tCall{ UNITS_GetId(pPlayer), pGame, tCommand, tTo };
    tWaiting.EmplaceFront(Forwarded<const unsigned long long&>(nPending), Forward(static_cast<Retry_140303A10&&>(tCall)));
    return 0;
}
