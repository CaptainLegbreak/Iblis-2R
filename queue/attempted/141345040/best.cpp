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

struct Name_141345040 : String_140035890
{
    __forceinline Name_141345040(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    __forceinline ~Name_141345040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct RefCount_141345040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct WeakRef_141345040
{
    void* pObject;                          // 0x00
    RefCount_141345040* pRep;               // 0x08

    __forceinline WeakRef_141345040(const WeakRef_141345040& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    __forceinline ~WeakRef_141345040()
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

struct ICallable_141345040
{
    virtual void Destroy(int nFlags);
};

extern void* g_00000001417F9E60[];   // 0x00000001417F9E60

struct TcpClientImpl_141345040;

// The posted callable (its move is 0x14134B170).
struct Callable_141345040
{
    void** pVtbl;                           // 0x00
    TcpClientImpl_141345040* pClient;       // 0x08
    long long nQueued;                      // 0x10
    WeakRef_141345040 tSelf;                // 0x18

    __forceinline Callable_141345040(TcpClientImpl_141345040* pClient_, long long nQueued_, const WeakRef_141345040& tSelf_)
        : pClient(pClient_), nQueued(nQueued_), tSelf(tSelf_)
    {
        pVtbl = g_00000001417F9E60;
    }
};

// A callable of any type, held in place or on the heap (bit 0 set).
struct Function_141345040
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_141345040(TcpClientImpl_141345040* pClient, long long nQueued, const WeakRef_141345040& tSelf)
    {
        new (aStorage) Callable_141345040(pClient, nQueued, tSelf);
    }
    __forceinline ~Function_141345040()
    {
        ICallable_141345040* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1)
            ? reinterpret_cast<ICallable_141345040*>(Word() & ~1ull)
            : reinterpret_cast<ICallable_141345040*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct IExecutor_141345040
{
    virtual void Slot0();
    virtual void* Post(const String_140035890& sName, Function_141345040& fnCall);
};

struct Pending_141345040;
void sub_00000001413467B0(Pending_141345040* pPending, void** ppHandle);   // 0x00000001413467B0

struct TcpClientImpl_141345040
{
    char pad00[0x18];
    IExecutor_141345040* pExecutor;         // 0x18
    char pad20[0x10];
    char tPending[0x2B8];                   // 0x30
    WeakRef_141345040 tSelf;                // 0x2E8

    void OnSocketConnected();
};

// 0x0000000141345040
void TcpClientImpl_141345040::OnSocketConnected()
{
    _LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    WeakRef_141345040 tWeakSelf = tSelf;
    void* pHandle = pExecutor->Post(Name_141345040("TcpClientImpl::bsSocketConnected", 0x20), Function_141345040(this, tNow.QuadPart, tWeakSelf));
    sub_00000001413467B0((Pending_141345040*)tPending, &pHandle);
}
