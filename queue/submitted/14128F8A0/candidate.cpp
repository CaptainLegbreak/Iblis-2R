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
    virtual void* void_vtable();   // 0x0000000140078600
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

extern const char g_000000014170DBB8[];   // 0x000000014170DBB8
extern const char g_000000014170DC58[];   // 0x000000014170DC58
extern const char g_000000014170DB68[];   // 0x000000014170DB68
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_14128F8A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_14128F8A0() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct List_14128F8A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_14128F8A0() : pData(nullptr), nCount(0), nCapacity(0) {}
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
struct RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(RTL_SRWLOCK* SRWLock);
struct Context_14128F8A0 { void* p00; void* p08; };
struct RwLock_14128F8A0
{
    void* p;                                // 0x00

    __forceinline RwLock_14128F8A0() { InitializeSRWLock((RTL_SRWLOCK*)this); }
};
struct Part_14128F8A0
{
    const void* pVtbl0;                     // 0x00
    const void* pVtbl8;                     // 0x08  the listener's
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    List_14128F8A0 tList1;                          // 0x30
    List_14128F8A0 tList2;                          // 0x48
    RwLock_14128F8A0 tLock;                         // 0x60
    List_14128F8A0 tList3;                          // 0x68
    List_14128F8A0 tList4;                          // 0x80
    void* pContext;                         // 0x98

    __forceinline Part_14128F8A0(Context_14128F8A0* pOwner, void* p6, void* p7, void* p8, void* p9)
        : pVtbl0(g_000000014170DBB8), pVtbl8(g_000000014170DC58), p10(p6), p18(p7), p20(p8), p28(p9)
    {
        pContext = &pOwner->p08;
    }
};
// The same table with the flag that newer builds have behind it.
struct FlaggedTable_14128F8A0 : Table_14128F8A0
{
    bool bFlag;                             // 0x20

    __forceinline FlaggedTable_14128F8A0() { bFlag = false; }
};
struct Queue_14128F8A0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    FlaggedTable_14128F8A0 tTable;                  // 0x10

    __forceinline Queue_14128F8A0() : p08(nullptr) {}
};
// The class's own vtable pointers are stored by hand where the compiler would.
struct Bases_14128F8A0 : Part_14128F8A0, Queue_14128F8A0
{
    __forceinline Bases_14128F8A0(Context_14128F8A0* pOwner, void* p6, void* p7, void* p8, void* p9) : Part_14128F8A0(pOwner, p6, p7, p8, p9) { Queue_14128F8A0::pVtbl = g_000000014170DB68; }
};
struct Service_14128F8A0 : Bases_14128F8A0
{
    Dispatcher* pDispatcher;                // 0xD8
    bool bD8;                               // 0xE0
    bool bD9;                               // 0xE1
    void* pE0;                              // 0xE8

    __forceinline Service_14128F8A0(Context_14128F8A0* pOwner, Dispatcher* pTheDispatcher, void* p6, void* p7, void* p8, void* p9)
        : Bases_14128F8A0(pOwner, p6, p7, p8, p9), pDispatcher(pTheDispatcher), bD8(false), bD9(false), pE0(nullptr)
    {
        pDispatcher->Add((IListener*)&pVtbl8);
    }
};
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_14128F8A0 : RefCount_14128D6C0
{
    union { Service_14128F8A0 tObject; };         // 0x10

    __forceinline ServiceCount_14128F8A0(Context_14128F8A0*& pOwner, Dispatcher*& pDispatcher, void*& p6, void*& p7, void*& p8, void*& p9) : tObject(pOwner, pDispatcher, p6, p7, p8, p9) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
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
struct Holder_14128F8A0
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_14128F8A0> tService;    // 0x08

    Holder_14128F8A0() : pVtbl(g_0000000141709820) {}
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

struct ObjectRef_14128F8A0
{
    Holder_14128F8A0* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_14128F8A0(const SharedRef<Holder_14128F8A0>& o)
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
    ObjectRef_14128F8A0 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_14128F8A0>& o)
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

struct Registry_14128F8A0
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Service_14128F8A0* sub_000000014128F8A0(void* pUnused1, Context_14128F8A0* pOwner, Dispatcher* pDispatcher, void* pUnused5, void* p6, void* p7, void* p8, void* p9);
};

// 0x000000014128F8A0
Service_14128F8A0* Registry_14128F8A0::sub_000000014128F8A0(void* pUnused1, Context_14128F8A0* pOwner, Dispatcher* pDispatcher, void* pUnused5, void* p6, void* p7, void* p8, void* p9)
{
    SharedRef<Holder_14128F8A0> tHolder = MakeShared<Holder_14128F8A0>();
    tHolder.pObject->tService = MakeShared<Service_14128F8A0, ServiceCount_14128F8A0>(pOwner, pDispatcher, p6, p7, p8, p9);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
