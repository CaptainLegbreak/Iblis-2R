// iblis: std:c++17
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
#pragma intrinsic(_InterlockedExchangeAdd)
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
template<class T> struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared() : pObject(nullptr), pRep(nullptr) {}
    Shared(const Shared& t);
    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
    __forceinline Shared& operator=(Shared&& t) { return *reinterpret_cast<Shared*>(sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t))); }
    __forceinline void Set(T* p, IRefCount* r)
    {
        IRefCount* const pOld = pRep;
        pObject = p;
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
    Weak(const Weak& t);
    ~Weak();
};
struct String_1412F27F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1412F27F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    String_1412F27F0(const String_1412F27F0& t);
    ~String_1412F27F0();
};
// A host and port: kind 2, the host text, the address and the port.
struct Address_1412BF6B0
{
    int nKind;                              // 0x00
    String_1412F27F0 tHost;                 // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412BF6B0(unsigned int n, unsigned short nP) { nKind = 2; nAddress = n; nPort = nP; }

    static __forceinline Address_1412BF6B0 Any(const unsigned short& nP) { Address_1412BF6B0 t(0, nP); return t; }
    Address_1412BF6B0(const Address_1412BF6B0& t);
};
struct GameMaster;
extern const char g_00000001417138F0[];   // 0x00000001417138F0
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141713460[];   // 0x0000000141713460
// Hears of the players who come in.
struct Observer
{
    const void* pVtbl;                      // 0x00
    GameMaster* pMaster;                    // 0x08

    Observer(GameMaster* p) : pVtbl(g_00000001417138F0), pMaster(p) {}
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

    Block() : tCounts(g_0000000141713460) {}
    template<class A> Block(A a) : tCounts(g_0000000141645AF8), tObject(a) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
struct IServer
{
    virtual Shared<IConnection> Listen(Address_1412BF6B0 tAddress, Weak<Observer> tObserver);
};
struct Host
{
    Shared<Observer> tObserver;             // 0x00
    Shared<IConnection> tListener;          // 0x10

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
struct GameMaster
{
    char a000[0x20];
    ILock* pLock;                           // 0x020
    char a028[0x38 - 0x28];
    IServer* pServer;                       // 0x038
    char a040[0x3e8 - 0x40];
    Shared<Host> tHost;                     // 0x3e8

    bool sub_00000001412F27F0(unsigned short nPort);
};

// Starts to listen for players on the port; false when it already does.
// 0x00000001412F27F0
bool GameMaster::sub_00000001412F27F0(unsigned short nPort)
{
    Guard tGuard(pLock);
    if (tHost.pObject)
        return false;
    {
        Block<Host>* const pBlock = new Block<Host>;
        tHost.Set(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
    }
    {
        Block<Observer>* const pBlock = new Block<Observer>(this);
        tHost.pObject->tObserver.Set(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
    }

    tHost.pObject->tListener = pServer->Listen(Address_1412BF6B0::Any(nPort), Weak<Observer>(tHost.pObject->tObserver));

    return true;
}
