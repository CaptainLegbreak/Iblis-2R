// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A formatted text.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    __forceinline const char* c_str() const { return pData; }
};
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct Target
{
    virtual void Destroy(int nFlags);
};
// A callable slot: inline, its vtable first, or on the heap behind a pointer whose lowest bit is set; 1 alone is empty.
struct Callback
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback() {}
    Callback(Callback&& t)
    {
        nValue = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(&t));
    }
    ~Callback()
    {
        Target* p = (*(const unsigned char*)&nValue & 1) ? (Target*)(nValue & ~1ull) : (Target*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
class __declspec(novtable) RefCount_14128D6C0
{
public:
    RefCount_14128D6C0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* void_vtable();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared reference: the object and its control block.
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    RefCount_14128D6C0* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_14128D6C0* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    template <class U> SharedRef(SharedRef<U>&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_14128D6C0* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef t(static_cast<SharedRef&&>(o));
        t.Swap(*this);
        return *this;
    }
};

// Keeps the counts of an object without the object.
template <class T> struct WeakRef
{
    T* pObject;                       // 0x00
    RefCount_14128D6C0* pRefCount;    // 0x08

    WeakRef(const SharedRef<T>& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakRef(const WeakRef&);
    ~WeakRef();
};
struct Address
{
    int nType;                              // 0x00
    char* pData;                            // 0x08  the host's name
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
    char aBuffer[0x10];                     // 0x20
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    __forceinline Address(int n, unsigned short nThePort) { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; nType = n; nAddress = 0; nPort = nThePort; }
    Address(const Address&);
    ~Address();
};
struct Socket;
struct Listener;
struct ISockets
{
    virtual SharedRef<Socket> Open(Address tAddress, WeakRef<Listener> tListener);
};
struct GameMaster
{
    char a000[0x30];
    ISockets* pSockets;                     // 0x030
    char a038[0x210 - 0x38];
    IProgress tProgress;                    // 0x210
};
extern void* g_0000000141713690[];   // 0x0000000141713690
extern void* g_00000001417132B0[];   // 0x00000001417132B0
struct Ref;
struct UpnpTest
{
    char a00[0xA0];

    void sub_00000001412F01D0(unsigned short nPort, const Ref& tFirst, const Ref& tSecond) const;   // 0x00000001412F01D0
};
struct OnData
{
    void* a[4];
    __forceinline OnData(GameMaster* p, const unsigned long long* n, SharedRef<Socket>* pS, SharedRef<Listener>* pL) { a[0] = p; a[1] = (void*)n; a[2] = pS; a[3] = pL; }
};
struct Function : Callback
{
    __forceinline Function(const OnData& t) { nValue = (unsigned long long)g_00000001417132B0; new (aStorage) OnData(t); }
};
struct Listener
{
    void** pVtbl;                           // 0x00
    unsigned short nPort;                   // 0x08
    Callback tOnData;                       // 0x10
    void* a38[6];                           // 0x38

    __forceinline Listener(Callback&& t) : pVtbl(g_0000000141713690), nPort(0), tOnData(static_cast<Callback&&>(t)), a38() { for (int i = 0; i < 6; ++i) a38[i] = nullptr; }
};
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class A> __forceinline RefCountObject(const A& a) : tObject(Function(a)) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400786B0
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};
__forceinline SharedRef<Listener> MakeListener(const OnData& a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObject<Listener>), 0x10);
    RefCountObject<Listener>* const pRep = new (pMemory) RefCountObject<Listener>(a);
    SharedRef<Listener> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}
// The socket that was opened, with its counts.
struct Opened
{
    Socket* pObject;                        // 0x00
    RefCount_14128D6C0* pRefCount;          // 0x08

    Opened() : pObject(nullptr), pRefCount(nullptr) {}
    void Take(SharedRef<Socket>&& o)
    {
        Socket* const p = o.pObject;
        RefCount_14128D6C0* const c = o.pRefCount;
        o.pObject = nullptr;
        o.pRefCount = nullptr;
        pObject = p;
        pRefCount = c;
    }
    ~Opened()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_14128D6C0* const p = pRefCount;
            p->Destroy();
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                pRefCount->DeleteThis();
        }
    }
};
struct BindTest
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    UpnpTest tUpnp;                         // 0x10

    void sub_00000001412F0870() const;
};

// Binds the port that games use, or another one when it is taken, and goes on to the router.
// 0x00000001412F0870
void BindTest::sub_00000001412F0870() const
{
    pMaster->tProgress.Report(nId, 0, "Checking binding UDP to port 6112...", "Bind.Commencing");
    SharedRef<Listener> tListener;
    Opened tSocket;
    SharedRef<Socket> tOther;
    tListener = MakeListener(OnData(pMaster, &nId, &tOther, &tListener));
    tSocket.Take(pMaster->pSockets->Open(Address(2, 6112), tListener));
    if (tListener.pObject->nPort == 6112)
        pMaster->tProgress.Report(nId, 1, "\tSuccess.", "Bind.Success|port=6112");
    else
        pMaster->tProgress.Report(nId, 2, String_0000000140B47220("\tBound to port %u", tListener.pObject->nPort).c_str(), String_0000000140B47220("Bind.Success|port=%u", tListener.pObject->nPort).c_str());
    tUpnp.sub_00000001412F01D0(tListener.pObject->nPort, reinterpret_cast<const Ref&>(tListener), tOther.pObject ? reinterpret_cast<const Ref&>(tOther) : reinterpret_cast<const Ref&>(tSocket));
}
