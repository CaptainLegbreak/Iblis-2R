// iblis: std:c++17
#include <atomic>
#include <new>
namespace Known_1412EBAE0
{
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129A550(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A550
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned short& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A550(tName, tDescription, nDefault, nFlags, this);
    }
};
// An open hash table that starts empty.
struct Table_141311330
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141311330() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_141311330
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_141311330() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    __forceinline IPayload_14007FF80* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this; }
};
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses
struct PayloadSlot_141095C00
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = ((Slot_14007FF80*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
// The same function where the original has it inline.
__forceinline void Swap(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther)
{
    PayloadSlot_141095C00 temp;
    temp.nValue = 1;
    sub_000000014007FF80(&temp.nValue, &pThis->nValue);
    pThis->Clear();
    sub_000000014007FF80(&pThis->nValue, &pOther->nValue);
    pOther->Clear();
    sub_000000014007FF80(&pOther->nValue, &temp.nValue);
    temp.Clear();
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern void* g_000000014169E9E8[];   // 0x000000014169E9E8
// iblis: differs the others declare it as char[], this function needs the members
extern void* g_0000000141713598[];   // 0x0000000141713598
extern void* g_0000000141713510[];   // 0x0000000141713510
extern void* g_0000000141713788[];   // 0x0000000141713788
extern void* g_00000001417139E0[];   // 0x00000001417139E0
extern void* g_00000001417132E0[];   // 0x00000001417132E0
extern void* g_00000001417139B0[];   // 0x00000001417139B0
extern void* g_0000000141713280[];   // 0x0000000141713280
extern void* g_0000000141713568[];   // 0x0000000141713568
extern void* g_0000000141713538[];   // 0x0000000141713538

namespace { struct GameMaster; }
// Calls one of the game master client's functions.
struct MemberCall : PayloadSlot_141095C00
{
    __forceinline MemberCall(void** pTable, GameMaster* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(GameMaster**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Router_141311330
{
    PayloadSlot_141095C00 a00[6];           // 0x000
    char aF0[0x158 - 0xF0];

    Router_141311330(void* p);   // 0x0000000141311330

    __forceinline void Set(int n, MemberCall&& tCall) { sub_0000000141095C00(&tCall, &a00[n]); }
    __forceinline void SetInline(int n, MemberCall&& tCall) { Swap(&tCall, &a00[n]); }
};
struct ITransport_141325B70;
struct Service_14137F890
{
    ITransport_141325B70* pTransport;       // 0x00
    unsigned int nId;                       // 0x08

    Service_14137F890(ITransport_141325B70* p);   // 0x000000014137F890
};
struct IMutex
{
    virtual void Slot0();
    virtual void Lock(int nMilliseconds);
    virtual void Unlock();
};
struct Guard
{
    IMutex* const pMutex;

    __forceinline Guard(IMutex* p) : pMutex(p) { pMutex->Lock(0); }
    __forceinline ~Guard() { pMutex->Unlock(); }
};
struct InsertResult_1412ACD30
{
    void* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    bool bInserted;                         // 0x10
};
struct Set_1412ACD30
{
    // noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
    __declspec(noalias) InsertResult_1412ACD30 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};
struct IListener
{
    void** pVtbl;                           // 0x00

    __forceinline IListener() {}
};
// Tells its listeners about the network.
struct Dispatcher
{
    char a00[0x20];
    IMutex* pMutex;                         // 0x20
    char a28[0x78 - 0x28];
    Set_1412ACD30 tListeners;               // 0x78

    __forceinline void Add(void* pItem)
    {
        Guard tGuard(pMutex);
        tListeners.sub_000000014128D4E0(pItem);
    }
};
struct Vector
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Vector() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Shared
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
};
struct Address
{
    int nType;                              // 0x00
    unsigned short nPort;                   // 0x04
    unsigned int nAddress;                  // 0x08
    Text_141311330 tName;                   // 0x10

    __forceinline Address() : nType(0), nPort(0), nAddress(0) {}
};
struct Connector
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Table_141311330 tTable;                 // 0x10
    bool b30;                               // 0x30
    bool b31;                               // 0x31

    __forceinline Connector() : pVtbl(g_0000000141713788), p08(nullptr), b30(false), b31(false) {}
};
struct Session
{
    Vector t00;                             // 0x00
    Vector t18;                             // 0x18
    int n30;                                // 0x30
    Text_141311330 t38;                     // 0x38

    __forceinline Session() : n30(0) {}
};
struct Game
{
    int n00;                                // 0x00
    unsigned short n04;                     // 0x04
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    unsigned short n18;                     // 0x18
    Vector t20;                             // 0x20
    Shared t38;                             // 0x38
    int n48;                                // 0x48
    Text_141311330 t50;                     // 0x50

    __forceinline Game() : n00(0), n04(0), p08(nullptr), p10(nullptr), n18(0), n48(0) {}
};
struct GameMasterBase
{
    void** pVtbl;                           // 0x00

    __forceinline GameMasterBase() : pVtbl(g_000000014169E9E8) {}
};
struct GameMasterBases : GameMasterBase, IListener, Service_14137F890
{
    __forceinline GameMasterBases(ITransport_141325B70* p) : Service_14137F890(p)
    {
        GameMasterBase::pVtbl = g_0000000141713598;
        IListener::pVtbl = g_0000000141713510;
    }
};
// Finds and joins games through the game master.
namespace
{
struct GameMaster : GameMasterBases
{
    void* p20;                              // 0x020
    void* p28;                              // 0x028
    void* p30;                              // 0x030
    void* p38;                              // 0x038
    void* p40;                              // 0x040
    void* p48;                              // 0x048
    void* p50;                              // 0x050
    void* p58;                              // 0x058
    Dispatcher* pDispatcher;                // 0x060
    Router_141311330 tRouter;               // 0x068
    ConfigVar_141311330 tUpnpTimeout;       // 0x1C0
    ConfigVar_141311330 tBindAddress;       // 0x1D0
    ConfigVar_141311330 tKeepAliveInterval; // 0x1E0
    ConfigVar_141311330 tHeaderDelay;       // 0x1F0
    ConfigVar_141311330 tRetryCheckLatency; // 0x200
    Connector tConnector;                   // 0x210
    Session tSession;                       // 0x248
    Address tAddress;                       // 0x2A8
    Game tGame;                             // 0x2E0
    Table_141311330 t358;                   // 0x358
    Table_141311330 t378;                   // 0x378
    Table_141311330 t398;                   // 0x398
    int nState;                             // 0x3B8
    Vector t3C0;                            // 0x3C0
    bool b3D8;                              // 0x3D8
    Vector t3E0;                            // 0x3E0
    Table_141311330 t3F8;                   // 0x3F8
    bool b418;                              // 0x418
    bool b419;                              // 0x419

    __declspec(noinline) GameMaster(void* a20, ITransport_141325B70* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher);
};
}

// 0x00000001412EBAE0
GameMaster::GameMaster(void* a20, ITransport_141325B70* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher)
    : GameMasterBases(pTransport), p20(a20), p28(a28), p30(a30), p38(a38), p40(a40), p48(a48), p50(a50), p58(a58), pDispatcher(pTheDispatcher), tRouter(p58),
      tUpnpTimeout(Text_141311330("Client.GameMaster.UPNPTimeout", 29), 10000u, Text_141311330("", 0), 0x11),
      tBindAddress(Text_141311330("Client.GameMaster.BindAddress", 29), Value_141311330("0.0.0.0", 7), Text_141311330("", 0), 0x11),
      tKeepAliveInterval(Text_141311330("Client.GameMaster.ProxyKeepAliveInterval", 40), 15000u, Text_141311330("", 0), 0x11),
      tHeaderDelay(Text_141311330("Client.GameMaster.ProxyHeaderDelay", 34), 5000u, Text_141311330("", 0), 0x11),
      tRetryCheckLatency(Text_141311330("Client.GameMaster.RetryCheckLatency", 35), (unsigned short)3, Text_141311330("", 0), 0x11),
      nState(3), b3D8(false), b418(false), b419(false)
{
    pDispatcher->Add(static_cast<IListener*>(this));
    tRouter.Set(0, MemberCall(g_00000001417139E0, this));
    tRouter.Set(1, MemberCall(g_00000001417132E0, this));
    tRouter.SetInline(2, MemberCall(g_00000001417139B0, this));
    tRouter.Set(3, MemberCall(g_0000000141713280, this));
    tRouter.Set(4, MemberCall(g_0000000141713568, this));
    tRouter.SetInline(5, MemberCall(g_0000000141713538, this));
}
}
// Creates a service and keeps it: makes a shared holder, moves the new service into it and queues a record that refers to the holder.
// Returns the service.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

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

struct ITransport { void* pVtbl; };
struct Transport { void* p00; ITransport tTransport; };
typedef Known_1412EBAE0::GameMaster Service_14128E560;
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_14128E560 : RefCount_14128D6C0
{
    union { Service_14128E560 tObject; };         // 0x10

    __forceinline ServiceCount_14128E560(Transport& tFirst, void*& p2, void*& p3, unsigned long long& p4, unsigned long long& p5, unsigned long long& p6, unsigned long long& p7, unsigned long long& p8, unsigned long long& p9, unsigned long long& p10) : tObject(&tFirst.tTransport, (Known_1412EBAE0::ITransport_141325B70*)p2, p3, (void*)p4, (void*)p5, (void*)p6, (void*)p7, (void*)p8, (void*)p9, (Known_1412EBAE0::Dispatcher*)p10) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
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
struct Holder_14128E560
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_14128E560> tService;    // 0x08

    Holder_14128E560() : pVtbl(g_0000000141709820) {}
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

struct ObjectRef_14128E560
{
    Holder_14128E560* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_14128E560(const SharedRef<Holder_14128E560>& o)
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
    ObjectRef_14128E560 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_14128E560>& o)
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

struct Registry_14128E560
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Service_14128E560* sub_000000014128E560(Transport& tFirst, void* p2, void* p3, unsigned long long p4, unsigned long long p5, unsigned long long p6, unsigned long long p7, unsigned long long p8, unsigned long long p9, unsigned long long p10);
};

// 0x000000014128E560
Service_14128E560* Registry_14128E560::sub_000000014128E560(Transport& tFirst, void* p2, void* p3, unsigned long long p4, unsigned long long p5, unsigned long long p6, unsigned long long p7, unsigned long long p8, unsigned long long p9, unsigned long long p10)
{
    SharedRef<Holder_14128E560> tHolder = MakeShared<Holder_14128E560>();
    tHolder.pObject->tService = MakeShared<Service_14128E560, ServiceCount_14128E560>(tFirst, p2, p3, p4, p5, p6, p7, p8, p9, p10);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
