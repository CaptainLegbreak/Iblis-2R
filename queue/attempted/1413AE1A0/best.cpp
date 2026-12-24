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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, the top bit is set while the text is in aBuffer
    char aBuffer[16];                       // 0x18

    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct ServiceInfo_1413AE490
{
    unsigned int nId;                       // 0x00
    String_140035890 tName;                 // 0x08
    String_140035890 tFullName;             // 0x30
    String_140035890 tUnknown58;            // 0x58
    bool bUnknown80;                        // 0x80
};

struct Object_141352000;
struct Object_1413B4DE0;
void sub_0000000141352000(Object_141352000* pThis);   // 0x0000000141352000
struct Slice_1413B3150
{
    const char* text;
    unsigned long long length;
};
struct Owner_1413B3150
{
    unsigned int first;                     // 0x00
    unsigned int second;                    // 0x04
    char aUnknown08[0x120];

    Owner_1413B3150(unsigned int nService, unsigned int nMethod, const Slice_1413B3150* pName);   // 0x00000001413B3150
    ~Owner_1413B3150() { sub_0000000141352000((Object_141352000*)this); }
};

struct ITransport_1413B3EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void AddService(const ServiceInfo_1413AE490& tInfo);
    virtual void AddRequest(Owner_1413B3150& tMessage);
    virtual void AddHandler(Owner_1413B3150& tMessage);
};
void sub_0000000141419FB0(Object_1413B4DE0* pMessage);   // 0x0000000141419FB0

extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001418036E0[];   // 0x00000001418036E0
extern const char g_0000000141803728[];   // 0x0000000141803728
// What every service has: its id and transport, and the call that announces its names.
struct ServiceBase_1413AE490
{
    const void* pVtbl;                      // 0x00  stands in for the compiler's vtable stores
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    __forceinline ServiceBase_1413AE490(ITransport_1413B3EE0* p, unsigned int n) : pVtbl(g_000000014171B3F0), nId(n), pTransport(p)
    {
        pTransport->AddService(ServiceInfo_1413AE490{ n, String_140035890("igr", 3), String_140035890("classic.protocol.v1.igr.IGR", 27), String_140035890("", 0), false });
    }
};

// The service of the internet cafes.
struct Service_1413AE490 : ServiceBase_1413AE490
{
    __forceinline Service_1413AE490(ITransport_1413B3EE0* p) : ServiceBase_1413AE490(p, 0xC1641EC3)
    {
        {
            unsigned int nService = nId;
            Owner_1413B3150 tMessage(nService, 0xFDBFCB50, (const Slice_1413B3150*)&(const String_140035890&)String_140035890("CreateAuroraAccount", 19));
            sub_0000000141419FB0((Object_1413B4DE0*)&tMessage);
            pTransport->AddRequest(tMessage);
        }
    }
};
// An empty hash table: 8 buckets when it is first used, a maximum load factor of 1.
struct Table_1413AE490
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_1413AE490() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Listeners_1413AE490
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Table_1413AE490 tTable;                 // 0x10

    __forceinline Listeners_1413AE490() : p08(nullptr) { pVtbl = g_00000001418036E0; }
};
struct Part_1413AE490;
struct Owner_1413AE490
{
    void* pUnknown00;                       // 0x00
    void* pPart;                            // 0x08
};
// Stands in for the compiler's vtable store: the object's own table is in place before its members are constructed.
struct NamedService_1413AE490 : Service_1413AE490
{
    __forceinline NamedService_1413AE490(ITransport_1413B3EE0* p) : Service_1413AE490(p) { pVtbl = g_0000000141803728; }
};
struct Object_1413AE490 : NamedService_1413AE490
{
    void* pOwner;                           // 0x18
    ITransport_1413B3EE0* pSender;          // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    Listeners_1413AE490 tListeners;         // 0x40
    bool b70;                               // 0x70

    __forceinline Object_1413AE490(ITransport_1413B3EE0* pTransport, void* pPart, void* p3, void* p4, void* p5)
        : NamedService_1413AE490(pTransport), pOwner(pPart ? pPart : nullptr), pSender(pTransport), p28(p3), p30(p4), p38(p5), b70(false)
    {
    }
};
extern const char g_00000001417320F0[];   // 0x00000001417320F0
// The make_shared control block: counts, then the service in place.
struct RefCount_1413AE490
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount_1413AE490()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
    }
};
// The callee, whose body the link knew here.
namespace
{
struct Counted_1413AE490 : RefCount_1413AE490
{
    Object_1413AE490 tObject;               // 0x10

    __declspec(noinline) Counted_1413AE490(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5);
};
}
// Makes the service, which announces itself and its request to the transport.
// 0x00000001413AE490
Counted_1413AE490::Counted_1413AE490(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5)
    : tObject(pTransport, &tOwner.pPart, p3, p4, p5)
{
}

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
struct Holder_1413AE1A0
{
    const void* pVtbl;                        // 0x00
    SharedRef<Object_1413AE490> tService;    // 0x08

    Holder_1413AE1A0() : pVtbl(g_00000001417F6E50) {}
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

struct ObjectRef_1413AE1A0
{
    Holder_1413AE1A0* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_1413AE1A0(const SharedRef<Holder_1413AE1A0>& o)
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
    ObjectRef_1413AE1A0 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<Holder_1413AE1A0>& o)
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

struct Registry_1413AE1A0
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    Object_1413AE490* sub_00000001413AE1A0(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5);
};

// 0x00000001413AE1A0
Object_1413AE490* Registry_1413AE1A0::sub_00000001413AE1A0(ITransport_1413B3EE0* pTransport, Owner_1413AE490& tOwner, void* p3, void* p4, void* p5)
{
    SharedRef<Holder_1413AE1A0> tHolder = MakeShared<Holder_1413AE1A0>();
    tHolder.pObject->tService = MakeShared<Object_1413AE490, Counted_1413AE490>(pTransport, tOwner, p3, p4, p5);
    tList.EmplaceBack(reinterpret_cast<const Entry_141313EB0&>(static_cast<const Owner_141313C50&>(Owner_141313C50(tHolder))));
    return tHolder.pObject->tService.pObject;
}
