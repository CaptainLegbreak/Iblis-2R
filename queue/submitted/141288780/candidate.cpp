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

struct Settings_1412959D0;
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) Settings_1412959D0* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001412957D0(Settings_1412959D0* pSettings, void* pListener);   // 0x00000001412957D0
// iblis: differs the same object, seen through the types this unit names
extern const char g_000000014170A570[];   // 0x000000014170A570
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_141288780
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141288780() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct List_141288780
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_141288780() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Pair_141288780
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    __forceinline Pair_141288780() : pObject(nullptr) {}
    __forceinline void Take(Pair_141288780& t)
    {
        pCounts = t.pCounts;
        pObject = t.pObject;
        t.pCounts = nullptr;
        t.pObject = nullptr;
    }
};
struct Options_141288780
{
    void* p00;                              // 0x00
    Pair_141288780 tShared;                         // 0x08
    int n18;                                // 0x18

    __forceinline Options_141288780(Options_141288780&& t)
    {
        p00 = t.p00;
        n18 = t.n18;
        tShared.Take(t.tShared);
    }
};
struct Service_141288780
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable stores
    Options_141288780 tOptions;                     // 0x08
    Table_141288780 tFirst;                         // 0x28
    bool b48;                               // 0x48
    bool b49;                               // 0x49
    List_141288780 tList1;                          // 0x50
    List_141288780 tList2;                          // 0x68
    Table_141288780 tSecond;                        // 0x80

    __forceinline Service_141288780(Options_141288780&& t, bool b) : pVtbl(g_000000014170A570), tOptions(static_cast<Options_141288780&&>(t)), b48(b), b49(true)
    {
        Settings_1412959D0* const pSettings = sub_00000001412959D0();
        sub_00000001412957D0(pSettings, this);
    }
};
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_141288780 : RefCount_14128D6C0
{
    union { Service_141288780 tObject; };         // 0x10

    __forceinline ServiceCount_141288780(Options_141288780& t, const bool& b) : tObject(static_cast<Options_141288780&&>(t), b) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x0000000141293CF0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The callback that a service brings along.
Slot_14128DA80 sub_0000000141293D00(const SharedRef<Service_141288780>& tService);   // 0x0000000141293D00
// iblis: differs its definition returns the object that this slot holds
// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (like sub_000000014128DA80)
__forceinline Slot_14128DA80 MakeCallback(const SharedRef<Service_141288780>& tService)
{
    Slot_14128DA80 tSlot;
    tSlot = sub_0000000141293D00(tService);
    if (!tSlot.Get())
        return Slot_14128DA80(g_0000000141709860);
    return static_cast<Slot_14128DA80&&>(tSlot);
}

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
struct Holder_141288780
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_141288780> tService;    // 0x08

    Holder_141288780() : pVtbl(g_0000000141709820) {}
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

struct ObjectRef_141288780
{
    Holder_141288780* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_141288780(const SharedRef<Holder_141288780>& o)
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
    ObjectRef_141288780 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_141288780>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback(o.pObject->tService)), tHolder(o), nState(0) {}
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

struct Registry_141288780
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Service_141288780* sub_0000000141288780(Options_141288780& tOptions, const bool& bFlag);
};

// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x0000000141288780
Service_141288780* Registry_141288780::sub_0000000141288780(Options_141288780& tOptions, const bool& bFlag)
{
       // non-original: no code, see ScopeObject
    SharedRef<Holder_141288780> tHolder = MakeShared<Holder_141288780>();
    tHolder.pObject->tService = MakeShared<Service_141288780, ServiceCount_141288780>(tOptions, bFlag);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
