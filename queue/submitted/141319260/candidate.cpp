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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

extern void* g_00000001417F6E20[];   // 0x00000001417F6E20

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_141314010
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_141314010()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_141314010(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_141314010(Slot_141314010&& tOther) { nValue = 1; sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~Slot_141314010()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Slot_141314010& operator=(Slot_141314010&& tOther)
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (sub_0000000141314010, inlined here)
__forceinline Slot_141314010 MakeCallback()
{
    Slot_141314010 tSlot;
    tSlot = Slot_141314010();
    if (!tSlot.Get())
        return Slot_141314010(g_00000001417F6E20);
    return static_cast<Slot_141314010&&>(tSlot);
}

class __declspec(novtable) RefCount_141313C50
{
public:
    RefCount_141313C50() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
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
    RefCount_141313C50* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_141313C50* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_141313C50* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

extern const char g_00000001417F8AC0[];   // 0x00000001417F8AC0
extern const char g_00000001417F8B80[];   // 0x00000001417F8B80
extern const char g_00000001417F8A40[];   // 0x00000001417F8A40
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_141319260
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141319260() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct List_141319260
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_141319260() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct IListener;
struct InsertResult_141313A70
{
    void* aIterator[3];                     // 0x00
    bool bInserted;                         // 0x18

    InsertResult_141313A70(void* pNode, void* pBucket, void* pEnd, bool bNew);
};
struct Listeners
{
    unsigned long long nBuckets;            // 0x00

    InsertResult_141313A70 Insert(IListener* const& pListener);   // 0x0000000141313A70
};
struct Dispatcher
{
    char a00[0x138];
    Listeners tListeners;                   // 0x138

    __forceinline void Add(IListener* pListener) { tListeners.Insert(pListener); }
};
struct Context_141319260 { void* p00; void* p08; };
struct Interface_141319260
{
    const void* pVtbl;                      // 0x00
};
struct Listener_141319260
{
    const void* pVtbl;                      // 0x00
    void* pContext;                         // 0x08
    void* pSecond;                          // 0x10
    Dispatcher* pDispatcher;                // 0x18
};
struct Queue_141319260
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_141319260 tTable;                         // 0x10

    __forceinline Queue_141319260() : p08(nullptr) { pVtbl = g_00000001417F8A40; }
};
// The class's own vtable pointers are stored by hand where the compiler would.
struct Part_141319260 : Interface_141319260, Listener_141319260
{
    __forceinline Part_141319260(Context_141319260* pOwner, void* pTheSecond, Dispatcher* pTheDispatcher)
    {
        Interface_141319260::pVtbl = g_00000001417F8AC0;
        Listener_141319260::pVtbl = g_00000001417F8B80;
        pContext = &pOwner->p08;
        pSecond = pTheSecond;
        pDispatcher = pTheDispatcher;
    }
};
struct Bases_141319260 : Part_141319260, Queue_141319260
{
    __forceinline Bases_141319260(Context_141319260* pOwner, void* pTheSecond, Dispatcher* pTheDispatcher) : Part_141319260(pOwner, pTheSecond, pTheDispatcher) {}
};
struct Service_141319260 : Bases_141319260
{
    bool b58;                               // 0x58
    long long n60;                          // 0x60
    List_141319260 tList;                           // 0x68
    Table_141319260 tFirst;                         // 0x80
    void* pA0;                              // 0xA0
    Table_141319260 tSecond;                        // 0xA8

    __forceinline Service_141319260(Context_141319260* pOwner, void* pTheSecond, Dispatcher* pTheDispatcher)
        : Bases_141319260(pOwner, pTheSecond, pTheDispatcher), b58(false), n60(-1), pA0(nullptr)
    {
        pDispatcher->Add((IListener*)static_cast<Listener_141319260*>(this));
    }
};
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_141319260 : RefCount_141313C50
{
    union { Service_141319260 tObject; };         // 0x10

    __forceinline ServiceCount_141319260(Context_141319260*& pOwner, void*& pSecond, Dispatcher*& pDispatcher) : tObject(pOwner, pSecond, pDispatcher) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_141313C50
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
    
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
    tResult.pRefCount = reinterpret_cast<RefCount_141313C50*>(pRep);
    return tResult;
}

extern const char g_00000001417F6E50[];   // 0x00000001417F6E50
struct Holder_141319260
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_141319260> tService;    // 0x08

    Holder_141319260() : pVtbl(g_00000001417F6E50) {}
};

struct Text_141313CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141313CF0(const Text_141313CF0&);
    ~Text_141313CF0() {}
};
Text_141313CF0 sub_0000000141313CF0();   // 0x0000000141313CF0

struct ObjectRef_141319260
{
    Holder_141319260* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_141319260(const SharedRef<Holder_141319260>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_141313C50
{
    Text_141313CF0 tText;                     // 0x00
    Slot_141314010 tCallback;                 // 0x28
    ObjectRef_141319260 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<Holder_141319260>& o)
        : tText(sub_0000000141313CF0()), tCallback(MakeCallback()), tHolder(o), nState(0) {}
    ~Owner_141313C50();   // 0x0000000141313C50
};

struct Entry_141313EB0;
struct Vector_141313EB0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    Entry_141313EB0& EmplaceBack(const Entry_141313EB0& tValue);   // 0x0000000141313EB0
};

struct Registry_141319260
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    Service_141319260* sub_0000000141319260(Context_141319260* pOwner, void* pSecond, Dispatcher* pDispatcher);
};

// 0x0000000141319260
Service_141319260* Registry_141319260::sub_0000000141319260(Context_141319260* pOwner, void* pSecond, Dispatcher* pDispatcher)
{
    SharedRef<Holder_141319260> tHolder = MakeShared<Holder_141319260>();
    tHolder.pObject->tService = MakeShared<Service_141319260, ServiceCount_141319260>(pOwner, pSecond, pDispatcher);
    tList.EmplaceBack(reinterpret_cast<const Entry_141313EB0&>(static_cast<const Owner_141313C50&>(Owner_141313C50(tHolder))));
    return tHolder.pObject->tService.pObject;
}
