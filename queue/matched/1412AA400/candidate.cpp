// iblis: std:c++17
#include <atomic>
#include <new>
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// Stand in for the compiler's vtable stores, and for the tables of the function objects.
extern const char g_000000014170B138[];   // 0x000000014170B138
extern const char g_000000014170B230[];   // 0x000000014170B230
extern const char g_000000014170B0E8[];   // 0x000000014170B0E8
extern void* g_000000014170B290[];   // 0x000000014170B290
extern void* g_000000014170B170[];   // 0x000000014170B170
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* ConditionVariable);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct PacketService;
struct MemberCall : PayloadSlot_141095C00
{
    __forceinline MemberCall(void** pTable, PacketService* pOwner)
    {
        nValue = (unsigned long long)pTable;
        *(PacketService**)aStorage = pOwner;
    }
    __forceinline ~MemberCall() { Clear(); }
};
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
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
struct EmptySlot : PayloadSlot_141095C00
{
    __forceinline EmptySlot(Storage_14006E5A0* pFrom) { nValue = 1; sub_000000014006E5A0((Storage_14006E5A0*)this, pFrom); }
};
struct ZeroedSlot : PayloadSlot_141095C00
{
    __forceinline ZeroedSlot() : PayloadSlot_141095C00() { nValue = 1; }
};
struct Threads;
void sub_0000000141321540(Threads* pThreads);   // 0x0000000141321540
// The threads that packets are handled on, shared by every service.
struct Threads
{
    const void* pVtbl;                      // 0x00
    Lock tLock;                             // 0x08
    ZeroedSlot tCallback;                   // 0x10
    Table_141311330 tThreads;               // 0x38

    __forceinline Threads() : pVtbl(g_000000014170B0E8) { sub_0000000141321540(this); }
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
extern ThreadsOwner g_0000000141DCE1D0;   // 0x0000000141DCE1D0
// iblis: differs the pointer with what owns it: resetting it deletes the old threads
extern volatile long g_0000000141E78CFC;   // 0x0000000141E78CFC
struct IScheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* AddTimer(const Text_141311330& tName, unsigned int nMilliseconds, const MemberCall& tCall);   // +0x18
};
struct ITransport_141325B70;
struct Service_14136A7C0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    ITransport_141325B70* pTransport;       // 0x10

    Service_14136A7C0(ITransport_141325B70* p);   // 0x000000014136A7C0
};
struct Object_14136A390
{
    const void* pVtbl;                      // 0x00
    char aData[0x48];                       // 0x08

    Object_14136A390();   // 0x000000014136A390
};
struct Packet : Object_14136A390
{
    __forceinline Packet() { pVtbl = g_000000014170B230; }
};
struct List
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline List() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct PacketServiceBase : Service_14136A7C0
{
    __forceinline PacketServiceBase(ITransport_141325B70* p) : Service_14136A7C0(p) { pVtbl = g_000000014170B138; }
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

    PacketService(ITransport_141325B70* p, void* a18, IScheduler* pTheScheduler, Storage_14006E5A0* pCallback);
};
// Sets up the packet service. The first one starts the threads, has them call it, and sets a timer.
// 0x00000001412AA400
PacketService::PacketService(ITransport_141325B70* p, void* a18, IScheduler* pTheScheduler, Storage_14006E5A0* pCallback)
    : PacketServiceBase(p), p18(a18), pScheduler(pTheScheduler), tCallback(pCallback), pTimer(nullptr)
{
    if (_InterlockedExchangeAdd(&g_0000000141E78CFC, 1) == 0)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Threads), 16);
        g_0000000141DCE1D0.Reset(pMemory ? new (pMemory) Threads() : nullptr);
        g_0000000141DCE1D0->SetCallback(g_000000014170B290, this);
        pTimer = pScheduler->AddTimer(Text_141311330(g_0000000141568C30, 0), 500, MemberCall(g_000000014170B170, this));
    }
}
