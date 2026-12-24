// iblis: std:c++17
// When the last pending item is done, queues the follow-up job (a stateless callable) at priority 2 and keeps it in
// the module's current-job slot.
#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_140750900;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* g_000000014164CE98[];   // 0x000000014164CE98

struct Callable_1405057E0
{
    virtual void Destroy(int nFlags);
};

// The follow-up itself: a lambda without captures.
struct Lambda_1405057E0
{
    char c;                                 // the empty object's one byte: copied, never set
};
struct Holder_1405057E0
{
    const void** pVtbl;                           // 0x00
    Lambda_1405057E0 tLambda;               // 0x08

    Holder_1405057E0(const Lambda_1405057E0& t) : tLambda(t)
    {
        pVtbl = g_000000014164CE98;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_1405057E0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405057E0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405057E0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1405057E0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405057E0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_1405057E0*)new (aInline) Holder_1405057E0(t);
    }
};

struct Job_1405057E0
{
    void** pVtbl;                           // 0x00
    Storage_1405057E0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405057E0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    void Set(const Lambda_1405057E0& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_000000014066B3B0
{
    Job_1405057E0* pShared;                 // 0x00

    SharedPointer_000000014066B3B0(Job_1405057E0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    SharedPointer_000000014066B3B0(const SharedPointer_000000014066B3B0& t) : pShared(t.pShared)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_000000014066B3B0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};
// Defined here with its verified body: LTCG saw it, so the caller knows it leaves *pOther alone.
// 0x000000014066B3B0
static __declspec(noinline) SharedPointer_000000014066B3B0* sub_000000014066B3B0(SharedPointer_000000014066B3B0* pThis, const SharedPointer_000000014066B3B0* pOther)
{
    Job_1405057E0* pNew = pOther->pShared;
    Job_1405057E0* pOld = pThis->pShared;
    if (pNew != pOld)
    {
        if (pOld && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
        {
            ((SharedObject*)pOld)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pOld);
        }
        pThis->pShared = pNew;
        if (pNew)
            _InterlockedExchangeAdd16(&pNew->nRefs, 1);
    }
    return pThis;
}

extern long volatile g_0000000141EA8110;   // 0x0000000141EA8110
struct LockedSharedPointer
{
    char aCriticalSection[0x28];            // 0x00  CRITICAL_SECTION
    SharedPointer_000000014066B3B0 pShared; // 0x28
    bool bFlag;                             // 0x30
};
extern LockedSharedPointer g_0000000141D3A110;   // 0x0000000141D3A110

// 0x00000001405057E0
void sub_00000001405057E0(void* pUnused)
{
    if (_InterlockedExchangeAdd(&g_0000000141EA8110, -1) != 1)
        return;
    Lambda_1405057E0 tLambda[1];            // an array: its stack slot is not shared with tCurrent's
    Pools* pPools = sub_0000000140750C80();
    SharedPointer_000000014066B3B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405057E0), 8)) Job_1405057E0(&pPools->tAllocator));
    tJob.pShared->Set(tLambda[0]);
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 2);
    SharedPointer_000000014066B3B0 tQueued(tJob);
    SharedPointer_000000014066B3B0 tCurrent(tQueued);
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&g_0000000141D3A110);
    sub_000000014066B3B0(&g_0000000141D3A110.pShared, &tCurrent);
    g_0000000141D3A110.bFlag = false;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&g_0000000141D3A110);
}
