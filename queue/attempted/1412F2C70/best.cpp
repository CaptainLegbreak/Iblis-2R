// iblis: std:c++17
#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nNew, long nOld);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void ReleaseWeak1()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    __forceinline bool TryAdd()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
template<class T> struct Weak;
template<class T> struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared() : pObject(nullptr), pRep(nullptr) {}
    Shared(const Shared& t);
    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline explicit Shared(const Weak<T>& t) : pObject(t.pObject), pRep(t.pRep) { if (pRep && !pRep->TryAdd()) pObject = nullptr; }
    __forceinline void Swap(Shared& t) { T* const p = pObject; pObject = t.pObject; t.pObject = p; IRefCount* const r = pRep; pRep = t.pRep; t.pRep = r; }
    ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
    __forceinline Shared& operator=(Shared&& t) { return *reinterpret_cast<Shared*>(sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t))); }
    __forceinline void Set(const Weak<T>& t)
    {
        T* p = t.pObject;
        IRefCount* const r = t.pRep;
        if (r && !r->TryAdd())
            p = nullptr;
        Set(p, r);
    }
    __forceinline void Set(T* p, IRefCount* r)
    {
        pObject = p;
        IRefCount* const pOld = pRep;
        pRep = r;
        if (pOld)
            pOld->Release();
    }
};
template<class T> struct Weak
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Weak(const Shared<T>& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    Weak(const Weak& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~Weak()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->ReleaseWeak1();
    }
};
// A weak pointer as a callee gets it: the callee lets go of it.
template<class T> struct WeakIn
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    WeakIn(const Weak<T>& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    WeakIn(const WeakIn& t);
    ~WeakIn();
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        *pData = 0;
    }
    String_1400357E0(const String_1400357E0& t);
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
template<class T> struct Zero { T n; Zero() : n(0) {} void operator=(T t) { n = t; } };
struct BlzString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];

    BlzString() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; *pData = 0; }

    BlzString(const BlzString& t);
    ~BlzString() { if (!bLocal) { char* const p = pData; sub_0000000140B3AC60()->Free(p); } }
};
// A host and port: kind 2, the host text, the address and the port.
struct Address_1412BF6B0
{
    int nKind;                              // 0x00
    BlzString tHost;                 // 0x08
    unsigned int nAddress = 0;              // 0x30
    unsigned short nPort = 0;               // 0x34

    Address_1412BF6B0() = default;

};
// The same, handed over and destroyed by the callee.
struct AddressIn
{
    int nKind;                              // 0x00
    BlzString tHost;                 // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    AddressIn(unsigned int n, unsigned short nP) { nKind = 2; nAddress = n; nPort = nP; }
    AddressIn(const AddressIn& t);
};
struct GameMaster;
extern const char g_0000000141713370[];   // 0x0000000141713370
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
// Hears of the players who come in.
// Hears of what happens to one connection.
struct Listener
{
    const void* pVtbl;                      // 0x00
    GameMaster* pMaster;                    // 0x08
    void* pToken;                           // 0x10
    unsigned long long nId;                 // 0x18

    __forceinline Listener(GameMaster* p, void* pT, const unsigned long long& n, int) : pVtbl(g_0000000141713370), pMaster(p), pToken(pT), nId(n) {}
    Listener(GameMaster* p, void* pT, unsigned long long n) : pVtbl(g_0000000141713370), pMaster(p), pToken(pT), nId(n) {}
};
struct IConnection;
struct Counts
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0c

    Counts(const void* p) { nUses = 1; nWeaks = 1; pVtbl = p; }

};
template<class T> struct Block
{
    Counts tCounts;                         // 0x00
    T tObject;                              // 0x10

    template<class A, class B, class C> Block(A a, B b, C c) : tCounts(g_0000000141645AF8), tObject(a, b, c) {}
    __forceinline Block(GameMaster* a, void* b, const unsigned long long& c, int) : tCounts(g_0000000141645AF8), tObject(a, b, c, 0) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct IServer
{
    virtual void Slot0();
    virtual Shared<IConnection> Connect(AddressIn tAddress, WeakIn<Listener> tListener, const Address_1412BF6B0& tFrom);
};
struct ILock
{
    virtual void Slot0();
    virtual void Lock(int n);
    virtual void Unlock();
};
struct Guard
{
    ILock* pLock;

    Guard(ILock* p) : pLock(p) { pLock->Lock(0); }
    ~Guard() { pLock->Unlock(); }
};
// A connection and who hears of it.
struct Entry
{
    Shared<Listener> tListener;             // 0x00
    Shared<IConnection> tConnection;        // 0x10
};
struct ConnectionMap
{
    char a00[0x20];

    Entry& sub_00000001410E23C0(const unsigned long long& nId);   // 0x00000001410E23C0
};
__forceinline Block<Listener>* MakeBlock(GameMaster* a, void* b, unsigned long long c) { void* p = GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); if (!p) return nullptr; return ::new (p) Block<Listener>(a, b, c); }
__forceinline Block<Listener>* MakeBlock2(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); if (!p) return nullptr; return ::new (p) Block<Listener>(a, b, c); }
struct Flat { const void* pVtbl; long nUses; long nWeaks; const void* pVtbl2; GameMaster* pMaster; void* pToken; unsigned long long nId; };
__forceinline Block<Listener>* MakeBlock5(GameMaster* a, void* b, unsigned long long c) { Flat* p = (Flat*)GetAllocator()->Allocate(sizeof(Flat), 0x10); if (!p) return nullptr; p->nUses = 1; p->pVtbl = g_0000000141645AF8; p->nWeaks = 1; p->pVtbl2 = g_0000000141713370; p->pMaster = a; p->pToken = b; p->nId = c; return (Block<Listener>*)p; }
__forceinline Block<Listener>* MakeBlock6(GameMaster* a, void* b, const unsigned long long& c) { Flat* p = (Flat*)GetAllocator()->Allocate(sizeof(Flat), 0x10); if (!p) return nullptr; p->nUses = 1; p->pVtbl = g_0000000141645AF8; p->nWeaks = 1; p->pVtbl2 = g_0000000141713370; p->pMaster = a; p->pToken = b; p->nId = c; return (Block<Listener>*)p; }
struct ListenerBase { const void* pVtbl; ListenerBase(const void* p) : pVtbl(p) {} };
struct ListenerD : ListenerBase { GameMaster* pMaster; void* pToken; unsigned long long nId; ListenerD(GameMaster* a, void* b, const unsigned long long& c) : ListenerBase(g_0000000141713370), pMaster(a), pToken(b), nId(c) {} };
struct FlatD { Counts tCounts; ListenerD t; FlatD(GameMaster* a, void* b, const unsigned long long& c) : tCounts(g_0000000141645AF8), t(a, b, c) {} };
struct FlatE : Counts, ListenerD { FlatE(GameMaster* a, void* b, const unsigned long long& c) : Counts(g_0000000141645AF8), ListenerD(a, b, c) {} };
__forceinline Block<Listener>* MakeBlock7(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(Flat), 0x10); if (!p) return nullptr; return (Block<Listener>*)::new (p) FlatD(a, b, c); }
__forceinline Block<Listener>* MakeBlock8(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(Flat), 0x10); if (!p) return nullptr; return (Block<Listener>*)::new (p) FlatE(a, b, c); }
__forceinline Block<Listener>* MakeBlock9(GameMaster* a, void* b, const unsigned long long& c) { Flat* p = (Flat*)GetAllocator()->Allocate(sizeof(Flat), 0x10); if (!p) return nullptr; p->nUses = 1; p->pVtbl = g_0000000141645AF8; const void** pv = &p->pVtbl2; *pv = g_0000000141713370; p->nWeaks = 1;  p->pMaster = a; p->pToken = b; p->nId = c; return (Block<Listener>*)p; }
struct ListenerV
{
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Slot1();   // 0x0000000140063C80
    virtual int Slot2();   // 0x00000001412EAE20
    virtual int Slot3();   // 0x0000000140078600
    virtual void Slot4();   // 0x0000000140063C80
    virtual void Slot5();   // 0x00000001412EAE50
    GameMaster* pMaster; void* pToken; unsigned long long nId;
    ListenerV(GameMaster* a, void* b, const unsigned long long& c) : pMaster(a), pToken(b), nId(c) {}
};
struct FlatV { Counts tCounts; ListenerV t; FlatV(GameMaster* a, void* b, const unsigned long long& c) : tCounts(g_0000000141645AF8), t(a, b, c) {} };
__forceinline Block<Listener>* MakeBlockV(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(FlatV), 0x10); if (!p) return nullptr; return (Block<Listener>*)::new (p) FlatV(a, b, c); }
struct Tag {};
__forceinline void* operator new(unsigned long long, void* p, Tag) noexcept { return p; }
__forceinline Block<Listener>* P1(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); if (!p) return nullptr; return ::new (p, Tag()) Block<Listener>(a, b, c, 0); }
__forceinline Block<Listener>* P2(GameMaster* a, void* b, const unsigned long long& c) { void* p = GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); return ::new (p, Tag()) Block<Listener>(a, b, c, 0); }
__forceinline Block<Listener>* P3(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = static_cast<Block<Listener>*>(GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10)); if (p == nullptr) return p; ::new (p, Tag()) Block<Listener>(a, b, c, 0); return p; }
__forceinline Block<Listener>* P4(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = static_cast<Block<Listener>*>(GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10)); if (p == nullptr) return nullptr; ::new (&p->tCounts, Tag()) Counts(g_0000000141645AF8); ::new (&p->tObject, Tag()) Listener(a, b, c, 0); return p; }
__forceinline Block<Listener>* P5(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = static_cast<Block<Listener>*>(GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10)); if (p == nullptr) return nullptr; ::new (&p->tObject, Tag()) Listener(a, b, c, 0); ::new (&p->tCounts, Tag()) Counts(g_0000000141645AF8); return p; }
__forceinline Block<Listener>* P6(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = static_cast<Block<Listener>*>(GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10)); if (p == nullptr) return nullptr; p->tCounts.nUses = 1; p->tCounts.pVtbl = g_0000000141645AF8; p->tCounts.nWeaks = 1; struct V { const void* p; }; reinterpret_cast<V&>(p->tObject) = V{g_0000000141713370}; p->tObject.pMaster = a; p->tObject.pToken = b; p->tObject.nId = c; return p; }
__forceinline Shared<Listener> Q1(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = P1(a, b, c); return Shared<Listener>(&p->tObject, reinterpret_cast<IRefCount*>(p)); }
__forceinline Shared<Listener> Q2(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = P2(a, b, c); return Shared<Listener>(&p->tObject, reinterpret_cast<IRefCount*>(p)); }
__forceinline Shared<Listener> Q3(GameMaster* a, void* b, const unsigned long long& c) { Block<Listener>* p = P1(a, b, c); Shared<Listener> t(nullptr, reinterpret_cast<IRefCount*>(p)); t.pObject = &p->tObject; return t; }
__forceinline Block<Listener>* MakeBlock3(GameMaster* a, void* b, unsigned long long c) { Block<Listener>* p = (Block<Listener>*)GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); if (!p) return nullptr; p->tCounts.nUses = 1; p->tCounts.pVtbl = g_0000000141645AF8; p->tCounts.nWeaks = 1; p->tObject.pVtbl = g_0000000141713370; p->tObject.pMaster = a; p->tObject.pToken = b; p->tObject.nId = c; return p; }
__forceinline Block<Listener>* MakeBlock4(GameMaster* a, void* b, unsigned long long c) { Block<Listener>* p = (Block<Listener>*)GetAllocator()->Allocate(sizeof(Block<Listener>), 0x10); if (!p) return nullptr; ::new (&p->tCounts) Counts(g_0000000141645AF8); ::new (&p->tObject) Listener(a, b, c); return p; }
struct GameMaster
{
    unsigned long long NextId() { ++nLastConnection; return nLastConnection; }
    char a000[0x20];
    ILock* pLock;                           // 0x020
    char a028[0x38 - 0x28];
    IServer* pServer;                       // 0x038
    char a040[0x3f8 - 0x40];
    unsigned long long nLastConnection;     // 0x3f8
    ConnectionMap tConnections;             // 0x400

    void sub_00000001412F2C70(void* pToken, unsigned int nAddress, unsigned short nPort);
};

__forceinline Address_1412BF6B0 Make() { return Address_1412BF6B0(); }
__forceinline Address_1412BF6B0 Make2() { Address_1412BF6B0 t = {}; return t; }
__forceinline Address_1412BF6B0 Make3() { return {}; }
// Connects to a player at the address and port, under a number of its own.
// 0x00000001412F2C70
void GameMaster::sub_00000001412F2C70(void* pToken, unsigned int nAddress, unsigned short nPort)
{
    Guard tGuard(pLock);
    const unsigned long long n = ++nLastConnection; unsigned long long nId = n;
    Block<Listener>* const pBlock = P6(this, pToken, n);
    Shared<Listener> tListener(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));

    Weak<Listener> tWeak(tListener);
    Entry& tEntry = tConnections.sub_00000001410E23C0(nId);
    tEntry.tListener.Set(tWeak);
    Shared<IConnection>& rC = tEntry.tConnection;
    const Address_1412BF6B0 tFrom = Address_1412BF6B0();
    rC = pServer->Connect(AddressIn(nAddress, nPort), WeakIn<Listener>(tWeak), tFrom);
}
