// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
// Registers a protobuf service with the transport: its id and names, then each of its messages with the function that
// fills in the message's callbacks.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, the top bit is set while the text is in aBuffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct ServiceInfo_141370950
{
    unsigned int nId;                       // 0x00
    String_1400357E0 tName;                 // 0x08
    String_1400357E0 tFullName;             // 0x30
    String_1400357E0 tUnknown58;            // 0x58
    bool bUnknown80;                        // 0x80
};

struct Object_1412CCED0;
struct Object_141326A60;
void sub_00000001412CCED0(Object_1412CCED0* pThis);   // 0x00000001412CCED0
struct Slice_141324DE0
{
    const char* text;
    unsigned long long length;
};
struct Owner_141324DE0
{
    unsigned int first;                     // 0x00
    unsigned int second;                    // 0x04
    char aUnknown08[0x120];

    Owner_141324DE0(unsigned int nService, unsigned int nMethod, const Slice_141324DE0* pName);   // 0x0000000141324DE0
    ~Owner_141324DE0() { sub_00000001412CCED0((Object_1412CCED0*)this); }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_141370950
{
    virtual void Destroy(int nFlags);
};
extern void* g_0000000141717638[];   // 0x0000000141717638
extern void* g_000000014171CFF0[];   // 0x000000014171CFF0

// The callback a message goes to: a function object in place that carries the service.
struct Callback_141370950
{
    unsigned long long nValue;              // 0x00
    void* pService;                         // 0x08
    void* aUnused[3];                       // 0x10

    Callback_141370950(void** pVtbl, void* pOwner) { nValue = (unsigned long long)pVtbl; pService = pOwner; }
    ~Callback_141370950()
    {
        Callable_141370950* pObject = (*(const unsigned char*)&nValue & 1) ? (Callable_141370950*)(nValue & ~1ull) : (Callable_141370950*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&nValue);
        }
    }
};

struct ITransport_141325B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_141370950& tInfo);
    virtual void AddRequest(Owner_141324DE0& tMessage);
    virtual void AddHandler(Owner_141324DE0& tMessage);
};
void sub_0000000141370D80(Object_141326A60* pMessage);   // 0x0000000141370D80
void sub_0000000141370F20(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141370950* pCallback);   // 0x0000000141370F20
void sub_0000000141371220(Owner_141324DE0* pMessage, ITransport_141325B70* pTransport, Callback_141370950* pCallback);   // 0x0000000141371220
extern char g_000000014171D050[];   // 0x000000014171D050

// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_141370950
{
    void** pVtbl;                           // 0x00
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    __forceinline ServiceBase_141370950(ITransport_141325B70* p, unsigned int n) : nId(n)
    {
        // the original converts the pointer with its null test
        if (p)
            pTransport = p;
        else
            pTransport = nullptr;
        pVtbl = (void**)g_000000014171D050;
        pTransport->AddService(ServiceInfo_141370950{ n, String_1400357E0("gameversion", 11), String_1400357E0("classic.protocol.v1.game_version.GameVersion", 44), String_1400357E0("", 0), false });
    }
};

// The callee, whose body the link knew here.
namespace
{
struct Service_141370950 : ServiceBase_141370950
{
    __declspec(noinline) Service_141370950(ITransport_141325B70* p);
};
}

// 0x0000000141370950
Service_141370950::Service_141370950(ITransport_141325B70* p) : ServiceBase_141370950(p, 0x3D930F0E)
{
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xD48DE460, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("SetGameVersion", 14));
        sub_0000000141370D80((Object_141326A60*)&tMessage);
        pTransport->AddRequest(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0x1B1B8B2, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameUpdateRequired", 18));
        sub_0000000141370F20(&tMessage, pTransport, &(Callback_141370950&)Callback_141370950(g_0000000141717638, this));
        pTransport->AddHandler(tMessage);
    }
    {
        unsigned int nService = nId;
        Owner_141324DE0 tMessage(nService, 0xAA1A02D0, (const Slice_141324DE0*)&(const String_1400357E0&)String_1400357E0("GameUpdateCanceled", 18));
        sub_0000000141371220(&tMessage, pTransport, &(Callback_141370950&)Callback_141370950(g_000000014171CFF0, this));
        pTransport->AddHandler(tMessage);
    }
}

// 0x000000014128DE60  builds a listener state with its shared handler and queues a record that refers to it weakly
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
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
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

struct Context_14128DE60 { void* p00; void* p08; };
struct Other_14128DE60;

extern const char g_0000000141672B70[];   // 0x0000000141672B70
extern const char g_0000000141711BB8[];   // 0x0000000141711BB8
extern const char g_0000000141711B60[];   // 0x0000000141711B60
extern const char g_0000000141711C80[];   // 0x0000000141711C80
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
    void* pLast;                  // 0x28

    __forceinline ServiceImpl_14128DE60(ITransport_141325B70* pSource)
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

struct D2Message1413FF0E0Strc;
void* sub_00000001413702E0(D2Message1413FF0E0Strc* pObject);   // 0x00000001413702E0
struct Message_14128DE60
{
    const void* pVtbl;            // 0x00
    char a08[0x40];

    Message_14128DE60()
    {
        sub_00000001413702E0((D2Message1413FF0E0Strc*)this);
        pVtbl = g_0000000141711BF0;
    }
};

struct HandlerBase_14128DE60 : Interface_14128DE60, ServiceImpl_14128DE60, Listener_14128DE60
{
    __forceinline HandlerBase_14128DE60(ITransport_141325B70* pSource, Context_14128DE60* pOwner, Other_14128DE60* pOther_, void* pLast_)
        : ServiceImpl_14128DE60(pSource)
    {
        Interface_14128DE60::pVtbl = g_0000000141711BB8;
        pOther = pOther_;
        p08 = nullptr;
        ServiceImpl_14128DE60::pVtbl = (void**)g_0000000141711C80;
        pContext = &pOwner->p08;
        pLast = pLast_;
        Listener_14128DE60::pVtbl = g_0000000141711B60;
    }
};
// A queue that starts empty.
struct Queue_14128DE60
{
    unsigned long long nBlock;    // 0x00
    void* a08[4];                 // 0x08

    Queue_14128DE60() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};
struct Handler_14128DE60 : HandlerBase_14128DE60
{
    HashTable_14128DE60 tFirst;   // 0x48
    bool b68;                     // 0x68
    Message_14128DE60 tMessage;   // 0x70
    String_14128DE60 sName;       // 0xB8
    Queue_14128DE60 tQueue;       // 0xE0

    __forceinline Handler_14128DE60(ITransport_141325B70* pSource, Context_14128DE60* pOwner, Other_14128DE60* pOther, void* pLast)
        : HandlerBase_14128DE60(pSource, pOwner, pOther, pLast), b68(false) {}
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

    __forceinline void Add(const SharedRef<State_14128DE60>& t) { tList.EmplaceBack(Owner_14128D6C0(t)); }
    Handler_14128DE60* sub_000000014128DE60(ITransport_141325B70* pSource, Context_14128DE60* pContext, Other_14128DE60* pOther, void* pLast);
};

// Holds one parameter, so that its argument slot stays free.
template <class T> struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014128DE60
Handler_14128DE60* Registry_14128DE60::sub_000000014128DE60(ITransport_141325B70* pSource, Context_14128DE60* pContext, Other_14128DE60* pOther, void* pLast)
{
    SharedRef<State_14128DE60> tState = MakeShared<State_14128DE60>();
    SharedRef<Handler_14128DE60>& rH = tState.pObject->tHandler;
    {
        SharedRef<Handler_14128DE60> tMade(MakeShared<Handler_14128DE60>(pSource, pContext, pOther, pLast));
        RefCount_14128D6C0* const pOld = tState.pObject->tHandler.pRefCount;
        tState.pObject->tHandler.pRefCount = tMade.pRefCount;
        rH.pObject = tMade.pObject;
        tMade.pObject = nullptr;
        tMade.pRefCount = pOld;
    }
    tList.EmplaceBack(Owner_14128D6C0(tState));
    return tState.pObject->tHandler.pObject;
}
