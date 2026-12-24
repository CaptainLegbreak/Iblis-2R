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

extern const char g_000000014173C8C0[];   // 0x000000014173C8C0
extern const char g_00000001417FF478[];   // 0x00000001417FF478
extern const char g_00000001417FF440[];   // 0x00000001417FF440
extern const char g_00000001417FF518[];   // 0x00000001417FF518
extern const char g_00000001417FF168[];   // 0x00000001417FF168
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_141318B80
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141318B80() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct List_141318B80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List_141318B80() : pData(nullptr), nCount(0), nCapacity(0) {}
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
    char a00[0x20];
    ILock* pLock;                           // 0x20
    char a28[0x50];
    Listeners tListeners;                   // 0x78

    __forceinline void Add(IListener* pListener)
    {
        const ScopedLock tGuard(pLock);
        tListeners.Insert(pListener);
    }
};
struct Source_141318B80;
struct Service_141400870
{
    const void* pVtbl;                      // 0x00
    void* a08[2];

    Service_141400870(Source_141318B80* pSource);   // 0x0000000141400870
};
struct Context_141318B80 { void* p00; void* p08; };
struct Interface_141318B80
{
    const void* pVtbl;                      // 0x00

    __forceinline Interface_141318B80() : pVtbl(g_000000014173C8C0) {}
};
struct Sender_141318B80
{
    const void* pVtbl;                      // 0x00
    void* pContext;                         // 0x08
};
struct Queue_141318B80
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_141318B80 tTable;                         // 0x10

    __forceinline Queue_141318B80() : p08(nullptr) {}
};
// The class's own vtable pointers are stored by hand where the compiler would.
struct Bases_141318B80 : Interface_141318B80, Service_141400870, Sender_141318B80, Queue_141318B80
{
    __forceinline Bases_141318B80(Source_141318B80* pSource, Context_141318B80* pOwner) : Service_141400870(pSource)
    {
        Interface_141318B80::pVtbl = g_00000001417FF478;
        Service_141400870::pVtbl = g_00000001417FF440;
        Sender_141318B80::pVtbl = g_00000001417FF518;
        pContext = &pOwner->p08;
        Queue_141318B80::pVtbl = g_00000001417FF168;
    }
};
struct Service_141318B80 : Bases_141318B80
{
    Dispatcher* pDispatcher;                // 0x60
    bool b68;                               // 0x68
    List_141318B80 tList;                           // 0x70
    Table_141318B80 tFirst;                         // 0x88
    Table_141318B80 tSecond;                        // 0xA8

    __forceinline Service_141318B80(Source_141318B80* pSource, Context_141318B80* pOwner, Dispatcher* pTheDispatcher)
        : Bases_141318B80(pSource, pOwner), pDispatcher(pTheDispatcher), b68(false)
    {
        pDispatcher->Add((IListener*)static_cast<Sender_141318B80*>(this));
    }
};
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_141318B80 : RefCount_141313C50
{
    union { Service_141318B80 tObject; };         // 0x10

    __forceinline ServiceCount_141318B80(Source_141318B80*& pSource, Context_141318B80*& pOwner, Dispatcher*& pDispatcher) : tObject(pSource, pOwner, pDispatcher) {}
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
struct Holder_141318B80
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_141318B80> tService;    // 0x08

    Holder_141318B80() : pVtbl(g_00000001417F6E50) {}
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

struct ObjectRef_141318B80
{
    Holder_141318B80* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_141318B80(const SharedRef<Holder_141318B80>& o)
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
    ObjectRef_141318B80 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<Holder_141318B80>& o)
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

struct Registry_141318B80
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    Service_141318B80* sub_0000000141318B80(Source_141318B80* pSource, Context_141318B80* pOwner, Dispatcher* pDispatcher);
};

// 0x0000000141318B80
Service_141318B80* Registry_141318B80::sub_0000000141318B80(Source_141318B80* pSource, Context_141318B80* pOwner, Dispatcher* pDispatcher)
{
    SharedRef<Holder_141318B80> tHolder = MakeShared<Holder_141318B80>();
    tHolder.pObject->tService = MakeShared<Service_141318B80, ServiceCount_141318B80>(pSource, pOwner, pDispatcher);
    tList.EmplaceBack(reinterpret_cast<const Entry_141313EB0&>(static_cast<const Owner_141313C50&>(Owner_141313C50(tHolder))));
    return tHolder.pObject->tService.pObject;
}
