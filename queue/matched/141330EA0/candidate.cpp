// iblis: std:c++17
#include <atomic>
#include <new>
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

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern const char g_00000001417F86E0[];   // 0x00000001417F86E0
extern const char g_00000001417F87F0[];   // 0x00000001417F87F0
extern const char g_00000001417F8720[];   // 0x00000001417F8720
extern void* g_00000001417F8850[];   // 0x00000001417F8850
extern void* g_00000001417F87C0[];   // 0x00000001417F87C0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* ConditionVariable);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct PacketService;
struct MemberCall : PayloadSlot_14111A250
{
    __forceinline MemberCall(void** pTable, PacketService* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(PacketService**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Lock
{
    _RTL_SRWLOCK t;                         // 0x00

    __forceinline Lock() { InitializeSRWLock(&t); }
};
struct Condition
{
    _RTL_CONDITION_VARIABLE t;              // 0x00

    __forceinline Condition() { InitializeConditionVariable(&t); }
};
struct Guard
{
    _RTL_SRWLOCK* pLock;                    // 0x00

    __forceinline Guard(Lock& tLock) : pLock(&tLock.t) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Guard() { ReleaseSRWLockExclusive(pLock); }
};
// A callable that starts empty.
struct EmptySlot : PayloadSlot_14111A250
{
    __forceinline EmptySlot(Storage_1400781C0* pFrom) { nValue = 1; sub_00000001400781C0((Storage_1400781C0*)this, pFrom); }
};
struct ZeroedSlot : PayloadSlot_14111A250
{
    __forceinline ZeroedSlot() : PayloadSlot_14111A250() { nValue = 1; }
};
struct Threads;
void sub_0000000140A653B0(Threads* pThreads);   // 0x0000000140A653B0
// The threads that packets are handled on, shared by every service.
struct Threads
{
    const void* pVtbl;                      // 0x00
    Lock tLock;                             // 0x08
    ZeroedSlot tCallback;                   // 0x10
    Table_1413A0190 tThreads;               // 0x38

    __forceinline Threads() : pVtbl(g_00000001417F8720) { sub_0000000140A653B0(this); }
    __forceinline void SetCallback(void** pTable, PacketService* pOwner)
    {
        _RTL_SRWLOCK* const pLock = &tLock.t;
        AcquireSRWLockExclusive(pLock);
        {
            MemberCall tCall(pTable, pOwner);
            Swap(&tCall, &tCallback);
        }
        ReleaseSRWLockExclusive(pLock);
    }
};
struct IDestroy
{
    virtual void Destroy(int nFlags);
};
// Owns the threads.
struct ThreadsOwner
{
    Threads* p;                             // 0x00

    __forceinline void Reset(Threads* pNew)
    {
        Threads* const pOld = p;
        p = pNew;
        if (pOld)
            ((IDestroy*)pOld)->Destroy(1);
    }
    __forceinline Threads* operator->() const { return p; }
};
extern ThreadsOwner g_0000000141EBD5A0;   // 0x0000000141EBD5A0
// iblis: differs the pointer with what owns it: resetting it deletes the old threads
extern volatile long g_0000000141F67F6C;   // 0x0000000141F67F6C
struct IScheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* AddTimer(const Text_1413A0190& tName, unsigned int nMilliseconds, const MemberCall& tCall);   // +0x18
};
struct ITransport_1413B3EE0;
struct Service_1413F95B0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    ITransport_1413B3EE0* pTransport;       // 0x10

    Service_1413F95B0(ITransport_1413B3EE0* p);   // 0x00000001413F95B0
};
struct Object_1413F9180
{
    const void* pVtbl;                      // 0x00
    char aData[0x48];                       // 0x08

    Object_1413F9180();   // 0x00000001413F9180
};
struct Packet : Object_1413F9180
{
    __forceinline Packet() { pVtbl = g_00000001417F87F0; }
};
struct List
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct PacketServiceBase : Service_1413F95B0
{
    __forceinline PacketServiceBase(ITransport_1413B3EE0* p) : Service_1413F95B0(p) { pVtbl = g_00000001417F86E0; }
};
struct PacketService : PacketServiceBase
{
    void* p18;                              // 0x18
    IScheduler* pScheduler;                 // 0x20
    EmptySlot tCallback;                    // 0x28
    void* pTimer;                           // 0x50
    Lock tLock;                             // 0x58
    List tPackets;                          // 0x60
    Lock tPacketLock;                       // 0x78
    Condition tPacketReady;                 // 0x80
    Packet tPacket;                         // 0x88

    PacketService(ITransport_1413B3EE0* p, void* a18, IScheduler* pTheScheduler, Storage_1400781C0* pCallback);
};
// Sets up the packet service. The first one starts the threads, has them call it, and sets a timer.
// 0x0000000141330EA0
PacketService::PacketService(ITransport_1413B3EE0* p, void* a18, IScheduler* pTheScheduler, Storage_1400781C0* pCallback)
    : PacketServiceBase(p), p18(a18), pScheduler(pTheScheduler), tCallback(pCallback), pTimer(nullptr)
{
    if (_InterlockedExchangeAdd(&g_0000000141F67F6C, 1) == 0)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Threads), 16);
        g_0000000141EBD5A0.Reset(pMemory ? new (pMemory) Threads() : nullptr);
        g_0000000141EBD5A0->SetCallback(g_00000001417F8850, this);
        pTimer = pScheduler->AddTimer(Text_1413A0190(g_00000001415F6C40, 0), 500, MemberCall(g_00000001417F87C0, this));
    }
}
