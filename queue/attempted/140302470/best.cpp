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

#pragma pack(push, 1)
struct Command_140302470
{
    unsigned char nHeader;                  // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int n09;                                // 0x09
    int n0D;                                // 0x0D
    int n11;                                // 0x11
};
#pragma pack(pop)
// What the command makes for its second try.
struct Object_140302470
{
    virtual ~Object_140302470();
};
struct Owner_140302470
{
    Object_140302470* p;                    // 0x00

    __forceinline Owner_140302470() : p(nullptr) {}
    __forceinline Owner_140302470(Owner_140302470&& other) : p(other.p) { other.p = nullptr; }
    __forceinline ~Owner_140302470() { if (p) delete p; }
};
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141E3F510
// The default allocator, which is installed on first use.
static __forceinline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern void* g_0000000141645D78[];   // 0x0000000141645D78
struct Counted_140302470
{
    void** pVtbl;                           // 0x00
    int nStrong;                            // 0x08
    int nWeak;                              // 0x0C
    Owner_140302470 tValue;                 // 0x10

    __forceinline Counted_140302470(Owner_140302470&& t) : nStrong(1), nWeak(1), tValue(static_cast<Owner_140302470&&>(t)) { pVtbl = g_0000000141645D78; }
    void Release();
};
struct Shared_140302470
{
    Owner_140302470* pValue;                // 0x00
    Counted_140302470* pCounted;            // 0x08

    __forceinline Shared_140302470(Owner_140302470&& t)
    {
        void* p = GetAllocator()->Allocate(sizeof(Counted_140302470), 16);
        Counted_140302470* pNew = nullptr;
        if (p)
            pNew = new (p) Counted_140302470(static_cast<Owner_140302470&&>(t));
        pValue = &pNew->tValue;
        pCounted = pNew;
    }
    __forceinline Shared_140302470(Shared_140302470&& other) : pValue(other.pValue), pCounted(other.pCounted)
    {
        other.pValue = nullptr;
        other.pCounted = nullptr;
    }
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
// What the waiting call keeps.
struct Game_140302470;
struct Retry_140302470
{
    unsigned int nPlayerGUID;               // 0x00
    Shared_140302470 tShared;               // 0x08
    Game_140302470* pGame;                  // 0x18
    Command_140302470 tCommand;             // 0x20
    unsigned long long nMade;               // 0x38
};
extern void* g_0000000141645E00[];   // 0x0000000141645E00
template <class T> struct Holder_140302470
{
    void** pVtbl;                           // 0x000
    T tCall;                                // 0x008

    __forceinline Holder_140302470(const T& t) : tCall(t) { pVtbl = g_0000000141645E00; }
};
// A callable: in the object itself, or on the heap with the low bit of the pointer set.
struct Function_140302470
{
    unsigned long long nTagged;             // 0x00
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline Function_140302470(T t)
    {
        nTagged = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(Holder_140302470<T>), 16);
        if (pWhere != this)
            nTagged = reinterpret_cast<unsigned long long>(pWhere) | 1;
        new (static_cast<char*>(pWhere) + 8) T(static_cast<T&&>(t));
        *static_cast<void***>(pWhere) = g_0000000141645E00;
    }
};
// The arguments of one half of an entry, passed on by reference.
template <class T> struct Forwarded
{
    T&& t;

    __forceinline Forwarded(T&& a) : t(static_cast<T&&>(a)) {}
};
struct Entry_140302470
{
    unsigned long long nId;                 // 0x00
    Function_140302470 tCall;               // 0x08

    template <class A, class B> __forceinline Entry_140302470(Forwarded<A>& a, Forwarded<B>& b) : nId(static_cast<A&&>(a.t)), tCall(static_cast<B&&>(b.t)) {}
};
struct Link_140302470
{
    Link_140302470* pNext;                  // 0x00
    Link_140302470* pPrev;                  // 0x08
};
struct Waiting_140302470 : Link_140302470
{
    Entry_140302470 tEntry;                 // 0x10

    template <class A, class B> __forceinline Waiting_140302470(Forwarded<A>&& a, Forwarded<B>&& b) : tEntry(a, b) {}
};
struct WaitList_140302470 : Link_140302470
{
    unsigned long long nCount;              // 0x10

    template <class A, class B> __forceinline void EmplaceFront(Forwarded<A>&& a, Forwarded<B>&& b)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Waiting_140302470* pNode = new (pfnAllocate(pAllocator, sizeof(Waiting_140302470), 16)) Waiting_140302470(static_cast<Forwarded<A>&&>(a), static_cast<Forwarded<B>&&>(b));
        pNode->pNext = pNext;
        pNode->pPrev = this;
        pNext = pNode;
        pNode->pNext->pPrev = pNode;
        ++nCount;
    }
};
struct IService_140302470
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual unsigned long long GetPending();   // 0x70
};
struct Game_140302470
{
    char aUnk00000[0x5808];
    WaitList_140302470 tWaiting;            // 0x05808
    char aUnk05820[0x122E8];
    IService_140302470* pService;           // 0x17B08
};
__declspec(noalias) int sub_0000000140301920(Game_140302470* pGame, D2UnitStrc* pUnit, const Command_140302470* pData, bool bSet, void* pData2, void* pArg);   // 0x0000000140301920
static __forceinline unsigned int UNITS_GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwUnitId;
}

static __forceinline void ReadCommand(Command_140302470* pCommand, const void* pMessage, int nSize) { memcpy(pCommand, pMessage, nSize); }
template <class T> static __forceinline Forwarded<T> Forward(T&& t) { return Forwarded<T>(static_cast<T&&>(t)); }
// 0x0000000140302470
int sub_0000000140302470(Game_140302470* pGame, D2UnitStrc* pPlayer, void* pMessage, int nSize)
{
     
    D2_ASSERT(nSize == sizeof(Command_140302470));
    Command_140302470 tCommand;
    memcpy(&tCommand, pMessage, nSize);
    const Command_140302470 tCopy = tCommand;
    unsigned long long nMade = 0;
    Owner_140302470 tOwner;
    const unsigned long long nPending = pGame->pService->GetPending();
    const int nResult = sub_0000000140301920(pGame, pPlayer, &tCopy, false, &nMade, &tOwner);
    if (nResult != 4)
        return nResult;
    WaitList_140302470& tWaiting = pGame->tWaiting;
    const unsigned int nId = UNITS_GetId(pPlayer);
    tWaiting.EmplaceFront(Forwarded<const unsigned long long&>(nPending), Forward(Retry_140302470{ nId, Shared_140302470(static_cast<Owner_140302470&&>(tOwner)), pGame, tCommand, nMade }));
    return 0;
}
