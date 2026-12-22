// iblis: std:c++17
// TcpClientImpl: when the socket has connected, posts "TcpClientImpl::bsSocketConnected" to the executor with a
// callable that keeps this client, the time it was queued (QueryPerformanceCounter) and a weak reference to the
// client; the handle the executor returns is added to the client's pending list.
#include <new>
union _LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    unsigned long long nBuffer0, nBuffer1;   // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Name_141344EA0 : String_140035890
{
    __forceinline Name_141344EA0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    __forceinline ~Name_141344EA0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct RefCount_141344EA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct WeakRef_141344EA0
{
    void* pObject;                          // 0x00
    RefCount_141344EA0* pRep;               // 0x08

    __forceinline WeakRef_141344EA0(const WeakRef_141344EA0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    __forceinline ~WeakRef_141344EA0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct ICallable_141344EA0
{
    virtual void Destroy(int nFlags);
};

extern void* g_00000001417F9F58[];   // 0x00000001417F9F58

struct TcpClientImpl_141344EA0;

// The posted callable (its move is 0x14134B170).
struct Callable_141344EA0
{
    void** pVtbl;                           // 0x00
    TcpClientImpl_141344EA0* pClient;       // 0x08
    long long nQueued;                      // 0x10
    WeakRef_141344EA0 tSelf;                // 0x18

    __forceinline Callable_141344EA0(TcpClientImpl_141344EA0* pClient_, long long nQueued_, const WeakRef_141344EA0& tSelf_)
        : pClient(pClient_), nQueued(nQueued_), tSelf(tSelf_)
    {
        pVtbl = g_00000001417F9F58;
    }
};

// A callable of any type, held in place or on the heap (bit 0 set).
struct Function_141344EA0
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_141344EA0(TcpClientImpl_141344EA0* pClient, long long nQueued, const WeakRef_141344EA0& tSelf)
    {
        new (aStorage) Callable_141344EA0(pClient, nQueued, tSelf);
    }
    __forceinline ~Function_141344EA0()
    {
        ICallable_141344EA0* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_141344EA0*>(Word() & ~1ull)
            : reinterpret_cast<ICallable_141344EA0*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct IExecutor_141344EA0
{
    virtual void Slot0();
    virtual void* Post(const String_140035890& sName, Function_141344EA0& fnCall);
};

struct SRWLOCK_141344EA0 { void* p; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_141344EA0* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_141344EA0* pLock);
struct SRWGuard_141344EA0
{
    SRWLOCK_141344EA0* pLock;
    __forceinline SRWGuard_141344EA0(SRWLOCK_141344EA0& t) : pLock(&t) { AcquireSRWLockExclusive(&t); }
    __forceinline ~SRWGuard_141344EA0() { ReleaseSRWLockExclusive(pLock); }
};
struct Connection_140820600;
struct Param1_140820600 { bool value; };
void sub_0000000140820600(Connection_140820600* pConnection, Param1_140820600 bOn_p);   // 0x0000000140820600
struct Pending_141344EA0;
void sub_00000001413467B0(Pending_141344EA0* pPending, void** ppHandle);   // 0x00000001413467B0

struct TcpClientImpl_141344EA0
{
    char pad00[0x8];
    Connection_140820600* pConnection;      // 0x08
    char pad10[0x8];
    IExecutor_141344EA0* pExecutor;         // 0x18
    char pad20[0x10];
    char tPending[0x280];                   // 0x30
    bool bWatched;                          // 0x2B0
    bool bConnected;                        // 0x2B1
    SRWLOCK_141344EA0 tLock;                // 0x2B8
    char pad2C0[0x28];
    WeakRef_141344EA0 tSelf;                // 0x2E8

    void OnSocketConnected(void* pNoDelay);
};

// 0x0000000141344EA0
void TcpClientImpl_141344EA0::OnSocketConnected(void* pNoDelay)
{
    _LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    if (pNoDelay)
        sub_0000000140820600(pConnection, Param1_140820600{true});
    if (bWatched)
    {
        SRWGuard_141344EA0 tGuard(tLock);
        bConnected = true;
    }
    WeakRef_141344EA0 tWeakSelf = tSelf;
    IExecutor_141344EA0* p = pExecutor;
    void* pHandle = p->Post(Name_141344EA0("TcpClientImpl::bsSocketConnected", 0x20), Function_141344EA0(this, tNow.QuadPart, tWeakSelf));
    sub_00000001413467B0((Pending_141344EA0*)tPending, &pHandle);
}
