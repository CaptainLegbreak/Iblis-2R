// iblis: std:c++17
// Creates a service and keeps it: makes a shared holder, moves the new service into it and queues a record that refers to the holder.
// Returns the service.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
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
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

extern void* g_0000000141709860[];   // 0x0000000141709860

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_14128DA80
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_14128DA80()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_14128DA80(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_14128DA80(Slot_14128DA80&& tOther) { nValue = 1; sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~Slot_14128DA80()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Slot_14128DA80& operator=(Slot_14128DA80&& tOther)
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
        sub_000000014007FF80(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (sub_000000014128DA80, inlined here)
__forceinline Slot_14128DA80 MakeCallback()
{
    Slot_14128DA80 tSlot;
    tSlot = Slot_14128DA80();
    if (!tSlot.Get())
        return Slot_14128DA80(g_0000000141709860);
    return static_cast<Slot_14128DA80&&>(tSlot);
}

class __declspec(novtable) RefCount_14128D6C0
{
public:
    RefCount_14128D6C0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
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
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

extern const char g_000000014164FC50[];   // 0x000000014164FC50
extern const char g_0000000141712198[];   // 0x0000000141712198
extern const char g_0000000141712130[];   // 0x0000000141712130
extern const char g_0000000141712398[];   // 0x0000000141712398
extern const char g_0000000141711F88[];   // 0x0000000141711F88
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_141292620
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141292620() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct List_141292620
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_141292620() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct ILock
{
    virtual void Slot0();
    virtual void Enter(int nMode);
    virtual void Leave();
};
struct ScopedLock
{
    ILock* const pLock;

    __forceinline explicit ScopedLock(ILock* p) : pLock(p) { pLock->Enter(0); }
    __forceinline ~ScopedLock() { pLock->Leave(); }
};
struct IListener;
struct InsertResult_14128D4E0
{
    void* aIterator[3];                     // 0x00
    bool bInserted;                         // 0x18

    InsertResult_14128D4E0(void* pNode, void* pBucket, void* pEnd, bool bNew);
};
struct Listeners
{
    unsigned long long nBuckets;            // 0x00

    InsertResult_14128D4E0 Insert(IListener* const& pListener);   // 0x000000014128D4E0
};
struct Dispatcher
{
    char a00[0x20];
    ILock* pLock;                           // 0x20
    char a28[0x58];
    Listeners tListeners;                   // 0x80

    __forceinline void Add(IListener* pListener)
    {
        const ScopedLock tGuard(pLock);
        tListeners.Insert(pListener);
    }
};
struct Source_141292620;
struct Service_141371A60
{
    const void* pVtbl;                      // 0x00
    void* a08[2];

    Service_141371A60(Source_141292620* pSource);   // 0x0000000141371A60
};
struct Context_141292620 { void* p00; void* p08; };
struct Interface_141292620
{
    const void* pVtbl;                      // 0x00

    __forceinline Interface_141292620() : pVtbl(g_000000014164FC50) {}
};
struct Sender_141292620
{
    const void* pVtbl;                      // 0x00
    void* pContext;                         // 0x08
};
struct Queue_141292620
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_141292620 tTable;                         // 0x10
    bool b30;                               // 0x30

    __forceinline Queue_141292620() : p08(nullptr), b30(false) {}
};
// The class's own vtable pointers are stored by hand where the compiler would.
struct Bases_141292620 : Interface_141292620, Service_141371A60, Sender_141292620, Queue_141292620
{
    __forceinline Bases_141292620(Source_141292620* pSource, Context_141292620* pOwner) : Service_141371A60(pSource)
    {
        Interface_141292620::pVtbl = g_0000000141712198;
        Service_141371A60::pVtbl = g_0000000141712130;
        Sender_141292620::pVtbl = g_0000000141712398;
        pContext = &pOwner->p08;
        Queue_141292620::pVtbl = g_0000000141711F88;
    }
};
struct Service_141292620 : Bases_141292620
{
    Dispatcher* pDispatcher;                // 0x68
    bool b70;                               // 0x70
    List_141292620 tList;                           // 0x78
    Table_141292620 tFirst;                         // 0x90
    Table_141292620 tSecond;                        // 0xB0

    __forceinline Service_141292620(Source_141292620* pSource, Context_141292620* pOwner, Dispatcher* pTheDispatcher)
        : Bases_141292620(pSource, pOwner), pDispatcher(pTheDispatcher), b70(false)
    {
        pDispatcher->Add((IListener*)static_cast<Sender_141292620*>(this));
    }
};
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_141292620 : RefCount_14128D6C0
{
    union { Service_141292620 tObject; };         // 0x10

    __forceinline ServiceCount_141292620(Source_141292620*& pSource, Context_141292620*& pOwner, Dispatcher*& pDispatcher) : tObject(pSource, pOwner, pDispatcher) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Slot1() override;   // 0x0000000140078600
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Slot1() override;   // 0x0000000140078600
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
    
};
template <class T, class R = RefCountObject<T>, class... A> __forceinline SharedRef<T> MakeShared(A&... a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(R), 0x10);
    R* pRep;
    if (!pMemory)
        pRep = nullptr;
    else
        pRep = new (pMemory) R(a...);
    SharedRef<T> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}

extern const char g_0000000141709820[];   // 0x0000000141709820
struct Holder_141292620
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_141292620> tService;    // 0x08

    Holder_141292620() : pVtbl(g_0000000141709820) {}
};

struct Text_14128D760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14128D760(const Text_14128D760&);
    ~Text_14128D760() {}
};
Text_14128D760 sub_000000014128D760();   // 0x000000014128D760

struct ObjectRef_141292620
{
    Holder_141292620* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_141292620(const SharedRef<Holder_141292620>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_14128D6C0
{
    Text_14128D760 tText;                     // 0x00
    Slot_14128DA80 tCallback;                 // 0x28
    ObjectRef_141292620 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_141292620>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback()), tHolder(o), nState(0) {}
    ~Owner_14128D6C0();   // 0x000000014128D6C0
};

struct Entry_14128D920;
struct Vector_14128D920
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    Entry_14128D920& EmplaceBack(const Entry_14128D920& tValue);   // 0x000000014128D920
};

struct Registry_141292620
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Service_141292620* sub_0000000141292620(Source_141292620* pSource, Context_141292620* pOwner, Dispatcher* pDispatcher);
};

// 0x0000000141292620
Service_141292620* Registry_141292620::sub_0000000141292620(Source_141292620* pSource, Context_141292620* pOwner, Dispatcher* pDispatcher)
{
    SharedRef<Holder_141292620> tHolder = MakeShared<Holder_141292620>();
    tHolder.pObject->tService = MakeShared<Service_141292620, ServiceCount_141292620>(pSource, pOwner, pDispatcher);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
