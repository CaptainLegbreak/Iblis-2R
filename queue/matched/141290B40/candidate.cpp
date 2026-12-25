// iblis: std:c++17
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
struct Answers_1412E5000;
struct Loop_1412E5000
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Start(Answers_1412E5000* pAnswers);
    virtual void Slot3();
    virtual bool IsReady();
};
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;             // 0x00
    unsigned int dwHighDateTime;            // 0x04
};
typedef void (*GetSystemTimeFn_1412E5000)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_1412E5000 g_0000000141C2D868;   // 0x0000000141C2D868
// A time in nanoseconds.
struct Time_1412E5000
{
    long long n;                            // 0x00
};
inline Time_1412E5000 Now_1412E5000()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; unsigned long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    const unsigned long long nTicks = tValue.n - 116444736000000000ull;
    return Time_1412E5000{static_cast<long long>(nTicks * 100)};
}
inline Time_1412E5000 operator-(const Time_1412E5000& a, const Time_1412E5000& b) { return Time_1412E5000{a.n - b.n}; }
inline Time_1412E5000 Ms_1412E5000(int n) { return Time_1412E5000{n * 1000000ll}; }
struct Map_1412E5000
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412E5000() : nBuckets(8)
    {
        nCount = 0;
        ppBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};
struct Vector_1412E5000
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_1412E5000() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Object_141350690
{
    const void* pVtbl;                      // 0x00
    char a08[0x60];                         // 0x08

    Object_141350690();   // 0x0000000141350690
};
struct Owner_1412E52B0
{
    void SchedulePingKill();   // 0x00000001412E52B0
};
struct sub_0000000141373680_Target;
void sub_00000001412E57D0(sub_0000000141373680_Target* pTarget, int nValue);   // 0x00000001412E57D0
extern void* g_00000001417125B0[];   // 0x00000001417125B0
// iblis: differs the same object, under the type this unit uses
extern void* g_0000000141712638[];   // 0x0000000141712638
extern void* g_0000000141712518[];   // 0x0000000141712518
extern void* g_00000001417125A0[];   // 0x00000001417125A0

struct Settings_1412E5000
{
    int nPullAfter;                         // 0x00
    int nPulls;                             // 0x04
    int nPingAfter;                         // 0x08
    int nKillAfter;                         // 0x0C
    unsigned long long nTries;              // 0x10

    Settings_1412E5000() : nPullAfter(300000), nPulls(5), nPingAfter(4000), nKillAfter(5000), nTries(3) {}
};
struct Requests_1412E5000
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Vector_1412E5000 tList;                 // 0x10
    Map_1412E5000 tMap;                     // 0x28

    Requests_1412E5000() : pVtbl(g_0000000141712638), p08(nullptr) {}
};
namespace { struct Client_1412E5000; }
struct Waiting_1412E5000
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Map_1412E5000 tMap;                             // 0x10

    Waiting_1412E5000() : pVtbl(g_00000001417125A0), p08(nullptr) {}
};
struct Answers_1412E5000
{
    void** pVtbl;                           // 0x00
    Client_1412E5000* pClient;                      // 0x08

    Answers_1412E5000(Client_1412E5000* p) : pVtbl(g_0000000141712518), pClient(p) {}
};
// The client that pings the servers of a region.
// The callee, whose body the link knew here.
namespace
{
struct Client_1412E5000
{
    void** pVtbl;                           // 0x000
    void* p008;                             // 0x008
    Loop_1412E5000* pLoop;                  // 0x010
    void* p018;                             // 0x018
    void* p020;                             // 0x020
    void* p028;                             // 0x028
    void* p030;                             // 0x030
    void* p038;                             // 0x038
    Requests_1412E5000 tRequests;           // 0x040
    Answers_1412E5000 tAnswers;             // 0x088
    Waiting_1412E5000 tWaiting;             // 0x098
    bool b0C8 = false;                      // 0x0C8
    Settings_1412E5000 tSettings;           // 0x0D0
    void* p0E0;                             // 0x0E8
    int n0E8;                               // 0x0F0
    Object_141350690 tIps;                  // 0x0F8
    Map_1412E5000 tMap158;                  // 0x160
    Map_1412E5000 tMap178;                  // 0x180
    Time_1412E5000 tLastPull;               // 0x1A0
    Map_1412E5000 tMap1A0;                  // 0x1A8
    void* p1C0;                             // 0x1C8
    void* p1C8;                             // 0x1D0
    Vector_1412E5000 tList1D0;              // 0x1D8

    __declspec(noinline) Client_1412E5000(void* pThe008, Loop_1412E5000* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038);
};
}

// 0x00000001412E5000
Client_1412E5000::Client_1412E5000(void* pThe008, Loop_1412E5000* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038)
    : pVtbl(g_00000001417125B0), p008(pThe008), pLoop(pTheLoop), p018(pThe018), p020(pThe020), p028(pThe028), p030(pThe030), p038(pThe038)
    , tAnswers(this), p0E0(nullptr), n0E8(0), tLastPull(Now_1412E5000() - Ms_1412E5000(tSettings.nPullAfter)), p1C8(nullptr)
{
    pLoop->Start(&tAnswers);
    if (pLoop->IsReady())
        sub_00000001412E57D0(reinterpret_cast<sub_0000000141373680_Target*>(this), 1);
    reinterpret_cast<Owner_1412E52B0*>(this)->SchedulePingKill();
}

// Creates a service and keeps it: makes a shared holder, moves the new service into it and queues a record that refers to the holder.
// Returns the service.
extern "C" void _ReadWriteBarrier(void);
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

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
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

struct Arg_141290B40;

struct Part_141290B40 { void* p; operator void*() { return this; } };
struct Owner2_141290B40 { void* p00; Part_141290B40 p08; };

extern const char g_0000000141709820[];   // 0x0000000141709820
struct Holder_141290B40
{
    const void* pVtbl;                        // 0x00
    SharedRef<Client_1412E5000> tService;    // 0x08

    Holder_141290B40() : pVtbl(g_0000000141709820) {}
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

struct ObjectRef_141290B40
{
    Holder_141290B40* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_141290B40(const SharedRef<Holder_141290B40>& o)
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
    ObjectRef_141290B40 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_141290B40>& o)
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

struct Registry_141290B40
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Client_1412E5000* sub_0000000141290B40(Owner2_141290B40* pOwner, Loop_1412E5000* p1, void* p2, void* p3, void* p4, void* p5, void* p6);
};

// 0x0000000141290B40
Client_1412E5000* Registry_141290B40::sub_0000000141290B40(Owner2_141290B40* pOwner, Loop_1412E5000* p1, void* p2, void* p3, void* p4, void* p5, void* p6)
{
    SharedRef<Holder_141290B40> tHolder = MakeShared<Holder_141290B40>();
    tHolder.pObject->tService = MakeShared<Client_1412E5000>(pOwner->p08, p1, p2, p3, p4, p5, p6);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
