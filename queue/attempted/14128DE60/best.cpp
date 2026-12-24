// 0x000000014128DE60  builds a listener state with its shared handler and queues a record that refers to it weakly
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
    virtual void* GetDeleter();   // 0x0000000140078600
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

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> __forceinline RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
    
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
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}

struct Source_141370950;
struct Service_141370950
{
    const void* pVtbl;            // 0x00
    void* a08[2];

    Service_141370950(Source_141370950* pSource);   // 0x0000000141370950
};
struct Context_14128DE60 { void* p00; void* p08; };
struct Other_14128DE60;

extern const char g_0000000141672B70[];   // 0x0000000141672B70
extern const char g_0000000141711BB8[];   // 0x0000000141711BB8
extern const char g_0000000141711B60[];   // 0x0000000141711B60
extern const char g_0000000141711BF0[];   // 0x0000000141711BF0

struct Interface_14128DE60
{
    const void* pVtbl;            // 0x00

    Interface_14128DE60() : pVtbl(g_0000000141672B70) {}
};
struct ServiceImpl_14128DE60 : Service_141370950
{
    void* pContext;               // 0x18
    Other_14128DE60* pOther;      // 0x20

    __forceinline ServiceImpl_14128DE60(Source_141370950* pSource)
        : Service_141370950(pSource) {}
};
struct Listener_14128DE60
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08

    Listener_14128DE60() {}
};

// An empty hash table: 8 buckets when it is first used, no buckets yet, a maximum load factor of 1.
struct HashTable_14128DE60
{
    unsigned long long nBuckets;  // 0x00
    void* pBuckets;               // 0x08
    unsigned long long nSize;     // 0x10
    float fMaxLoad;               // 0x18

    HashTable_14128DE60()
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};
struct String_14128DE60
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[16];             // 0x18

    String_14128DE60()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};

struct HandlerBase_14128DE60 : Interface_14128DE60, ServiceImpl_14128DE60, Listener_14128DE60
{
    __forceinline HandlerBase_14128DE60(Source_141370950* pSource, Context_14128DE60* pOwner, Other_14128DE60* pOther_)
        : ServiceImpl_14128DE60(pSource)
    {
        Interface_14128DE60::pVtbl = g_0000000141711BB8;
        pOther = pOther_;
        p08 = nullptr;
        ServiceImpl_14128DE60::pVtbl = g_0000000141711B60;
        pContext = &pOwner->p08;
        Listener_14128DE60::pVtbl = g_0000000141711BF0;
    }
};
struct Handler_14128DE60 : HandlerBase_14128DE60
{
    HashTable_14128DE60 tFirst;   // 0x40
    HashTable_14128DE60 tSecond;  // 0x60
    String_14128DE60 sName;       // 0x80

    __forceinline Handler_14128DE60(Source_141370950* pSource, Context_14128DE60* pOwner, Other_14128DE60* pOther)
        : HandlerBase_14128DE60(pSource, pOwner, pOther) {}
};

extern const char g_0000000141709820[];   // 0x0000000141709820
struct State_14128DE60
{
    const void* pVtbl;                        // 0x00
    SharedRef<Handler_14128DE60> tHandler;    // 0x08

    State_14128DE60() : pVtbl(g_0000000141709820) {}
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

struct ObjectRef_14128DE60
{
    State_14128DE60* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_14128DE60(const SharedRef<State_14128DE60>& o)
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
    ObjectRef_14128DE60 tState;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<State_14128DE60>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback()), tState(o), nState(0) {}
    ~Owner_14128D6C0();   // 0x000000014128D6C0
};

struct Vector_14128D920
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    void EmplaceBack(Owner_14128D6C0&& tRecord);   // 0x000000014128D920
};

struct Registry_14128DE60
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Handler_14128DE60* sub_000000014128DE60(Source_141370950* pSource, Context_14128DE60* pContext, Other_14128DE60* pOther);
};

// 0x000000014128DE60
Handler_14128DE60* Registry_14128DE60::sub_000000014128DE60(Source_141370950* pSource, Context_14128DE60* pContext, Other_14128DE60* pOther)
{
    SharedRef<State_14128DE60> tState = MakeShared<State_14128DE60>();
    tState.pObject->tHandler = MakeShared<Handler_14128DE60>(pSource, pContext, pOther);
    tList.EmplaceBack(Owner_14128D6C0(tState));
    return tState.pObject->tHandler.pObject;
}
