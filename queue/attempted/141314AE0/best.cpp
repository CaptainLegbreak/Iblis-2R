// iblis: std:c++17
#include <atomic>
#include <new>
namespace Known_14137A340
{
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141320B00(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320B00
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned short& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320B00(tName, tDescription, nDefault, nFlags, this);
    }
};
// An open hash table that starts empty.
struct Table_1413A0190
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_1413A0190() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_1413A0190
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_1413A0190() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    __forceinline IPayload_14008F8C0* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this; }
};
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses
struct PayloadSlot_14111A250
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)this)->Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// The same function where the original has it inline.
__forceinline void Swap(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther)
{
    PayloadSlot_14111A250 temp;
    temp.nValue = 1;
    sub_000000014008F8C0(&temp.nValue, &pThis->nValue);
    pThis->Clear();
    sub_000000014008F8C0(&pThis->nValue, &pOther->nValue);
    pOther->Clear();
    sub_000000014008F8C0(&pOther->nValue, &temp.nValue);
    temp.Clear();
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern void* g_000000014178BDC8[];   // 0x000000014178BDC8
// iblis: differs the others declare it as char[], this function needs the members
extern void* g_00000001417FFEF0[];   // 0x00000001417FFEF0
extern void* g_00000001417FFE38[];   // 0x00000001417FFE38
extern void* g_0000000141800048[];   // 0x0000000141800048
extern void* g_0000000141800238[];   // 0x0000000141800238
extern void* g_00000001417FFCB8[];   // 0x00000001417FFCB8
extern void* g_0000000141800298[];   // 0x0000000141800298
extern void* g_00000001417FFC88[];   // 0x00000001417FFC88
extern void* g_00000001417FFEC0[];   // 0x00000001417FFEC0
extern void* g_00000001417FFE60[];   // 0x00000001417FFE60

namespace { struct GameMaster; }
// Calls one of the game master client's functions.
struct MemberCall : PayloadSlot_14111A250
{
    __forceinline MemberCall(void** pTable, GameMaster* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(GameMaster**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Router_1413A0190
{
    PayloadSlot_14111A250 a00[6];           // 0x000
    char aF0[0x158 - 0xF0];

    Router_1413A0190(void* p);   // 0x00000001413A0190

    __forceinline void Set(int n, MemberCall&& tCall) { sub_000000014111A250(&tCall, &a00[n]); }
    __forceinline void SetInline(int n, MemberCall&& tCall) { Swap(&tCall, &a00[n]); }
};
struct ITransport_1413B3EE0;
struct Service_14140E6B0
{
    ITransport_1413B3EE0* pTransport;       // 0x00
    unsigned int nId;                       // 0x08

    Service_14140E6B0(ITransport_1413B3EE0* p);   // 0x000000014140E6B0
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
struct InsertResult_141333800
{
    void* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    bool bInserted;                         // 0x10
};
struct Set_141333800
{
    // noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
    __declspec(noalias) InsertResult_141333800 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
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
    Set_141333800 tListeners;               // 0x78

    __forceinline void Add(void* pItem)
    {
        Guard tGuard(pMutex);
        tListeners.sub_0000000141313A70(pItem);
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
    Text_1413A0190 tName;                   // 0x10

    __forceinline Address() : nType(0), nPort(0), nAddress(0) {}
};
struct Connector
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Table_1413A0190 tTable;                 // 0x10
    bool b30;                               // 0x30
    bool b31;                               // 0x31

    __forceinline Connector() : pVtbl(g_0000000141800048), p08(nullptr), b30(false), b31(false) {}
};
struct Session
{
    Vector t00;                             // 0x00
    Vector t18;                             // 0x18
    int n30;                                // 0x30
    Text_1413A0190 t38;                     // 0x38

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
    Text_1413A0190 t50;                     // 0x50

    __forceinline Game() : n00(0), n04(0), p08(nullptr), p10(nullptr), n18(0), n48(0) {}
};
struct GameMasterBase
{
    void** pVtbl;                           // 0x00

    __forceinline GameMasterBase() : pVtbl(g_000000014178BDC8) {}
};
struct GameMasterBases : GameMasterBase, IListener, Service_14140E6B0
{
    __forceinline GameMasterBases(ITransport_1413B3EE0* p) : Service_14140E6B0(p)
    {
        GameMasterBase::pVtbl = g_00000001417FFEF0;
        IListener::pVtbl = g_00000001417FFE38;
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
    Router_1413A0190 tRouter;               // 0x068
    ConfigVar_1413A0190 tUpnpTimeout;       // 0x1C0
    ConfigVar_1413A0190 tBindAddress;       // 0x1D0
    ConfigVar_1413A0190 tKeepAliveInterval; // 0x1E0
    ConfigVar_1413A0190 tHeaderDelay;       // 0x1F0
    ConfigVar_1413A0190 tRetryCheckLatency; // 0x200
    Connector tConnector;                   // 0x210
    Session tSession;                       // 0x248
    Address tAddress;                       // 0x2A8
    Game tGame;                             // 0x2E0
    Table_1413A0190 t358;                   // 0x358
    Table_1413A0190 t378;                   // 0x378
    Table_1413A0190 t398;                   // 0x398
    int nState;                             // 0x3B8
    Vector t3C0;                            // 0x3C0
    bool b3D8;                              // 0x3D8
    Vector t3E0;                            // 0x3E0
    Table_1413A0190 t3F8;                   // 0x3F8
    bool b418;                              // 0x418
    bool b419;                              // 0x419

    __declspec(noinline) GameMaster(void* a20, ITransport_1413B3EE0* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher);
};
}

// 0x000000014137A340
GameMaster::GameMaster(void* a20, ITransport_1413B3EE0* pTransport, void* a28, void* a30, void* a38, void* a40, void* a48, void* a50, void* a58, Dispatcher* pTheDispatcher)
    : GameMasterBases(pTransport), p20(a20), p28(a28), p30(a30), p38(a38), p40(a40), p48(a48), p50(a50), p58(a58), pDispatcher(pTheDispatcher), tRouter(p58),
      tUpnpTimeout(Text_1413A0190("Client.GameMaster.UPNPTimeout", 29), 10000u, Text_1413A0190("", 0), 0x11),
      tBindAddress(Text_1413A0190("Client.GameMaster.BindAddress", 29), Value_1413A0190("0.0.0.0", 7), Text_1413A0190("", 0), 0x11),
      tKeepAliveInterval(Text_1413A0190("Client.GameMaster.ProxyKeepAliveInterval", 40), 15000u, Text_1413A0190("", 0), 0x11),
      tHeaderDelay(Text_1413A0190("Client.GameMaster.ProxyHeaderDelay", 34), 5000u, Text_1413A0190("", 0), 0x11),
      tRetryCheckLatency(Text_1413A0190("Client.GameMaster.RetryCheckLatency", 35), (unsigned short)3, Text_1413A0190("", 0), 0x11),
      nState(3), b3D8(false), b418(false), b419(false)
{
    pDispatcher->Add(static_cast<IListener*>(this));
    tRouter.Set(0, MemberCall(g_0000000141800238, this));
    tRouter.Set(1, MemberCall(g_00000001417FFCB8, this));
    tRouter.SetInline(2, MemberCall(g_0000000141800298, this));
    tRouter.Set(3, MemberCall(g_00000001417FFC88, this));
    tRouter.Set(4, MemberCall(g_00000001417FFEC0, this));
    tRouter.SetInline(5, MemberCall(g_00000001417FFE60, this));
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

struct ITransport { void* pVtbl; };
struct Transport { void* p00; ITransport tTransport; };
typedef Known_14137A340::GameMaster Service_141314AE0;
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_141314AE0 : RefCount_141313C50
{
    union { Service_141314AE0 tObject; };         // 0x10

    __forceinline ServiceCount_141314AE0(Transport& tFirst, void*& p2, void*& p3, unsigned long long& p4, unsigned long long& p5, unsigned long long& p6, unsigned long long& p7, unsigned long long& p8, unsigned long long& p9, unsigned long long& p10) : tObject(&tFirst.tTransport, (Known_14137A340::ITransport_1413B3EE0*)p2, p3, (void*)p4, (void*)p5, (void*)p6, (void*)p7, (void*)p8, (void*)p9, (Known_14137A340::Dispatcher*)p10) {}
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
struct Holder_141314AE0
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_141314AE0> tService;    // 0x08

    Holder_141314AE0() : pVtbl(g_00000001417F6E50) {}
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

struct ObjectRef_141314AE0
{
    Holder_141314AE0* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_141314AE0(const SharedRef<Holder_141314AE0>& o)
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
    ObjectRef_141314AE0 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<Holder_141314AE0>& o)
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

struct Registry_141314AE0
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    Service_141314AE0* sub_0000000141314AE0(Transport& tFirst, void* p2, void* p3, unsigned long long p4, unsigned long long p5, unsigned long long p6, unsigned long long p7, unsigned long long p8, unsigned long long p9, unsigned long long p10);
};

// 0x0000000141314AE0
Service_141314AE0* Registry_141314AE0::sub_0000000141314AE0(Transport& tFirst, void* p2, void* p3, unsigned long long p4, unsigned long long p5, unsigned long long p6, unsigned long long p7, unsigned long long p8, unsigned long long p9, unsigned long long p10)
{
    SharedRef<Holder_141314AE0> tHolder = MakeShared<Holder_141314AE0>();
    tHolder.pObject->tService = MakeShared<Service_141314AE0, ServiceCount_141314AE0>(tFirst, p2, p3, p4, p5, p6, p7, p8, p9, p10);
    tList.EmplaceBack(reinterpret_cast<const Entry_141313EB0&>(static_cast<const Owner_141313C50&>(Owner_141313C50(tHolder))));
    return tHolder.pObject->tService.pObject;
}
