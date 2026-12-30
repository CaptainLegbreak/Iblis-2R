// Runs a player's command and, when it has to wait, queues a call that tries again once the wait is over.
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

struct Command_140301040
{
    int aValues[9];                         // 0x00

    };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
// What the waiting call keeps.
struct Game_140301040;
struct Retry_140301040
{
    int nPlayerGUID;                        // 0x00
    Game_140301040* pGame;                  // 0x08
    Command_140301040 tCommand;               // 0x10
};
extern void* g_0000000141645CE8[];   // 0x0000000141645CE8
template <class T> struct Holder_140301040
{
    void** pVtbl;                           // 0x000
    T tCall;                                // 0x008

    __forceinline Holder_140301040(const T& t) : tCall(t) { pVtbl = g_0000000141645CE8; }
};
// A callable: in the object itself, or on the heap with the low bit of the pointer set.
struct Function_140301040
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline Function_140301040(T t)
    {
        nTagged = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(Holder_140301040<T>), 16);
        if (pWhere != this)
            nTagged = reinterpret_cast<unsigned long long>(pWhere) | 1;
        new (static_cast<char*>(pWhere) + 8) T(t);
        *static_cast<void***>(pWhere) = g_0000000141645CE8;
    }
};
// The arguments of one half of an entry, passed on by reference.
template <class T> struct Forwarded
{
    T&& t;

    __forceinline Forwarded(T&& a) : t(static_cast<T&&>(a)) {}
};
struct Entry_140301040
{
    unsigned long long nId;                 // 0x00
    Function_140301040 tCall;               // 0x08

    template <class A, class B> __forceinline Entry_140301040(Forwarded<A>& a, Forwarded<B>& b) : nId(static_cast<A&&>(a.t)), tCall(static_cast<B&&>(b.t)) {}
};
struct Link_140301040
{
    Link_140301040* pNext;                  // 0x00
    Link_140301040* pPrev;                  // 0x08
};
struct Waiting_140301040 : Link_140301040
{
    Entry_140301040 tEntry;                 // 0x10

    template <class A, class B> __forceinline Waiting_140301040(Forwarded<A>&& a, Forwarded<B>&& b) : tEntry(a, b) {}
};
struct WaitList_140301040 : Link_140301040
{
    unsigned long long nCount;              // 0x10

    template <class A, class B> __forceinline void EmplaceFront(Forwarded<A>&& a, Forwarded<B>&& b)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Waiting_140301040* pNode = new (pfnAllocate(pAllocator, sizeof(Waiting_140301040), 16)) Waiting_140301040(static_cast<Forwarded<A>&&>(a), static_cast<Forwarded<B>&&>(b));
        pNode->pNext = pNext;
        pNode->pPrev = this;
        pNext = pNode;
        pNode->pNext->pPrev = pNode;
        ++nCount;
    }
};
struct IService_140301040
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual unsigned long long GetPending();   // 0x70
};
struct Game_140301040
{
    char aUnk00000[0x5808];
    WaitList_140301040 tWaiting;            // 0x05808
    char aUnk05820[0x122E8];
    IService_140301040* pService;           // 0x17B08
};
int sub_00000001403000B0(Game_140301040* pGame, D2UnitStrc* pPlayer, void* pData, bool bFlag);   // 0x00000001403000B0
// iblis: differs its result is compared with 4 here, so it returns one; the game is under the name this unit uses
static __forceinline unsigned int UNITS_GetId(const D2UnitStrc* pUnit)
{
    unsigned int nId = 0xFFFFFFFF;
    if (pUnit)
        nId = pUnit->dwUnitId;
    return nId;
}

template <class T> static __forceinline Forwarded<T> Forward(T&& t) { return Forwarded<T>(static_cast<T&&>(t)); }
// 0x0000000140301040
int sub_0000000140301040(Game_140301040* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
     
    D2_ASSERT(nSize == sizeof(Command_140301040));
    Command_140301040 tCommand;
    memcpy(&tCommand, pMessage, nSize);
    const unsigned long long nPending = pGame->pService->GetPending();
    const int nResult = sub_00000001403000B0(pGame, pPlayer, &tCommand, false);
    if (nResult != 4)
        return nResult;
    WaitList_140301040& tWaiting = pGame->tWaiting;
    Retry_140301040 tCall{ UNITS_GetId(pPlayer), pGame, tCommand };
    tWaiting.EmplaceFront(Forwarded<const unsigned long long&>(nPending), Forward(static_cast<Retry_140301040&&>(tCall)));
    return 0;
}
