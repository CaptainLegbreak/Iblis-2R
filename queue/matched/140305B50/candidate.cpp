// Hands a player's answer in a talk to the talk's code and, when it has to wait, queues a call that tries again later.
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

#pragma pack(push, 1)
struct Command_140305B50
{
    unsigned char nHeader;                  // 0x00
    unsigned int aData[5];                  // 0x01
};
#pragma pack(pop)
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
// What the waiting call keeps.
struct Game_140305B50;
struct Retry_140305B50
{
    unsigned int nPlayerGUID;                        // 0x00
    Game_140305B50* pGame;                  // 0x08
    Command_140305B50 tCommand;             // 0x10
};
extern void* g_0000000141645D98[];   // 0x0000000141645D98
template <class T> struct Holder_140305B50
{
    void** pVtbl;                           // 0x000
    T tCall;                                // 0x008

    __forceinline Holder_140305B50(const T& t) : tCall(t) { pVtbl = g_0000000141645D98; }
};
// A callable: in the object itself, or on the heap with the low bit of the pointer set.
struct Function_140305B50
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline Function_140305B50(T t)
    {
        nTagged = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(Holder_140305B50<T>), 16);
        if (pWhere != this)
            nTagged = reinterpret_cast<unsigned long long>(pWhere) | 1;
        new (static_cast<char*>(pWhere) + 8) T(t);
        *static_cast<void***>(pWhere) = g_0000000141645D98;
    }
};
// The arguments of one half of an entry, passed on by reference.
template <class T> struct Forwarded
{
    T&& t;

    __forceinline Forwarded(T&& a) : t(static_cast<T&&>(a)) {}
};
struct Entry_140305B50
{
    unsigned long long nId;                 // 0x00
    Function_140305B50 tCall;               // 0x08

    template <class A, class B> __forceinline Entry_140305B50(Forwarded<A>& a, Forwarded<B>& b) : nId(static_cast<A&&>(a.t)), tCall(static_cast<B&&>(b.t)) {}
};
struct Link_140305B50
{
    Link_140305B50* pNext;                  // 0x00
    Link_140305B50* pPrev;                  // 0x08
};
struct Waiting_140305B50 : Link_140305B50
{
    Entry_140305B50 tEntry;                 // 0x10

    template <class A, class B> __forceinline Waiting_140305B50(Forwarded<A>&& a, Forwarded<B>&& b) : tEntry(a, b) {}
};
struct WaitList_140305B50 : Link_140305B50
{
    unsigned long long nCount;              // 0x10

    template <class A, class B> __forceinline void EmplaceFront(Forwarded<A>&& a, Forwarded<B>&& b)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Waiting_140305B50* pNode = new (pfnAllocate(pAllocator, sizeof(Waiting_140305B50), 16)) Waiting_140305B50(static_cast<Forwarded<A>&&>(a), static_cast<Forwarded<B>&&>(b));
        pNode->pNext = pNext;
        pNode->pPrev = this;
        pNext = pNode;
        pNode->pNext->pPrev = pNode;
        ++nCount;
    }
};
struct IService_140305B50
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual unsigned long long GetPending();   // 0x70
};
struct Game_140305B50
{
    char aUnk00000[0x5808];
    WaitList_140305B50 tWaiting;            // 0x05808
    char aUnk05820[0x122E8];
    IService_140305B50* pService;           // 0x17B08
};
int NPC_HandleDialogMessage(Game_140305B50* pGame, D2UnitStrc* pPlayer, void* pData, bool bFlag);   // 0x0000000140304BE0
// iblis: differs it returns a result, which this caller reads; the unit that declares it void ignores it

static __forceinline unsigned int UNITS_GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwUnitId;
}

template <class T> static __forceinline Forwarded<T> Forward(T&& t) { return Forwarded<T>(static_cast<T&&>(t)); }
// 0x0000000140305B50
int sub_0000000140305B50(Game_140305B50* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
    D2_ASSERT(nSize == sizeof(Command_140305B50));
    Command_140305B50 tCommand;
    memcpy(&tCommand, pMessage, nSize);
    const unsigned long long nPending = pGame->pService->GetPending();
    const int nResult = NPC_HandleDialogMessage(pGame, pPlayer, &tCommand, false);
    if (nResult != 4)
        return nResult;
    WaitList_140305B50& tWaiting = pGame->tWaiting;
    Retry_140305B50 tCall{ UNITS_GetId(pPlayer), pGame, tCommand };
    tWaiting.EmplaceFront(Forwarded<const unsigned long long&>(nPending), Forward(static_cast<Retry_140305B50&&>(tCall)));
    return 0;
}
