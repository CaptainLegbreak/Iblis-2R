// 0x00000001413143F0  builds a listener state with its shared handler and queues a record that refers to it weakly
// iblis: std:c++17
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

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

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

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_141313C50
{
    union { T tObject; };         // 0x10

    template <class... A> __forceinline RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
    
};
template <class T, class... A> __forceinline SharedRef<T> MakeShared(A&... a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObject<T>), 0x10);
    RefCountObject<T>* pRep;
    if (!pMemory)
        pRep = nullptr;
    else
        pRep = new (pMemory) RefCountObject<T>(a...);
    SharedRef<T> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_141313C50*>(pRep);
    return tResult;
}

struct Source_1413FF750;
struct Service_1413FF750
{
    const void* pVtbl;            // 0x00
    void* a08[2];

    Service_1413FF750(Source_1413FF750* pSource);   // 0x00000001413FF750
};
struct Context_1413143F0 { void* p00; void* p08; };
struct Other_1413143F0;

extern const char g_000000014175FD70[];   // 0x000000014175FD70
extern const char g_00000001417FEF98[];   // 0x00000001417FEF98
extern const char g_00000001417FEF40[];   // 0x00000001417FEF40
extern const char g_00000001417FEFD0[];   // 0x00000001417FEFD0

struct Interface_1413143F0
{
    const void* pVtbl;            // 0x00

    Interface_1413143F0() : pVtbl(g_000000014175FD70) {}
};
struct ServiceImpl_1413143F0 : Service_1413FF750
{
    void* pContext;               // 0x18
    Other_1413143F0* pOther;      // 0x20

    __forceinline ServiceImpl_1413143F0(Source_1413FF750* pSource)
        : Service_1413FF750(pSource) {}
};
struct Listener_1413143F0
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08

    Listener_1413143F0() {}
};

// An empty hash table: 8 buckets when it is first used, no buckets yet, a maximum load factor of 1.
struct HashTable_1413143F0
{
    unsigned long long nBuckets;  // 0x00
    void* pBuckets;               // 0x08
    unsigned long long nSize;     // 0x10
    float fMaxLoad;               // 0x18

    HashTable_1413143F0()
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};
struct String_1413143F0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[16];             // 0x18

    String_1413143F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};

struct HandlerBase_1413143F0 : Interface_1413143F0, ServiceImpl_1413143F0, Listener_1413143F0
{
    __forceinline HandlerBase_1413143F0(Source_1413FF750* pSource, Context_1413143F0* pOwner, Other_1413143F0* pOther_)
        : ServiceImpl_1413143F0(pSource)
    {
        Interface_1413143F0::pVtbl = g_00000001417FEF98;
        pOther = pOther_;
        p08 = nullptr;
        ServiceImpl_1413143F0::pVtbl = g_00000001417FEF40;
        pContext = &pOwner->p08;
        Listener_1413143F0::pVtbl = g_00000001417FEFD0;
    }
};
struct Handler_1413143F0 : HandlerBase_1413143F0
{
    HashTable_1413143F0 tFirst;   // 0x40
    HashTable_1413143F0 tSecond;  // 0x60
    String_1413143F0 sName;       // 0x80

    __forceinline Handler_1413143F0(Source_1413FF750* pSource, Context_1413143F0* pOwner, Other_1413143F0* pOther)
        : HandlerBase_1413143F0(pSource, pOwner, pOther) {}
};

extern const char g_00000001417F6E50[];   // 0x00000001417F6E50
struct State_1413143F0
{
    const void* pVtbl;                        // 0x00
    SharedRef<Handler_1413143F0> tHandler;    // 0x08

    State_1413143F0() : pVtbl(g_00000001417F6E50) {}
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

struct ObjectRef_1413143F0
{
    State_1413143F0* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_1413143F0(const SharedRef<State_1413143F0>& o)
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
    ObjectRef_1413143F0 tState;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<State_1413143F0>& o)
        : tText(sub_0000000141313CF0()), tCallback(MakeCallback()), tState(o), nState(0) {}
    ~Owner_141313C50();   // 0x0000000141313C50
};

struct Vector_141313EB0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    void EmplaceBack(Owner_141313C50&& tRecord);   // 0x0000000141313EB0
};

struct Registry_1413143F0
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    Handler_1413143F0* sub_00000001413143F0(Source_1413FF750* pSource, Context_1413143F0* pContext, Other_1413143F0* pOther);
};

// 0x00000001413143F0
Handler_1413143F0* Registry_1413143F0::sub_00000001413143F0(Source_1413FF750* pSource, Context_1413143F0* pContext, Other_1413143F0* pOther)
{
    SharedRef<State_1413143F0> tState = MakeShared<State_1413143F0>();
    tState.pObject->tHandler = MakeShared<Handler_1413143F0>(pSource, pContext, pOther);
    tList.EmplaceBack(Owner_141313C50(tState));
    return tState.pObject->tHandler.pObject;
}
