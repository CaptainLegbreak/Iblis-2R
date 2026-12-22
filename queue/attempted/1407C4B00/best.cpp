// iblis: std:c++17
// Queues a job (a callable holding a copy of the task's target and its value) at priority 1 and returns its handle.
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_1407C1130;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const char g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_00000001417541D8[];   // 0x00000001417541D8

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference; a copy is taken only while the object is still alive.
struct SharedPtr_000000014054B4E0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_000000014054B4E0(const SharedPtr_000000014054B4E0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_000000014054B4E0(SharedPtr_000000014054B4E0&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~SharedPtr_000000014054B4E0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};


namespace
{
struct Lambda_1407C4B00
{
    SharedPtr_000000014054B4E0 tTarget;     // 0x00
    void* pValue;                           // 0x10

    Lambda_1407C4B00(const SharedPtr_000000014054B4E0& t, void* const& p) : tTarget(t), pValue(p) {}
    Lambda_1407C4B00(Lambda_1407C4B00&& t) : tTarget(std::move(t.tTarget)), pValue(t.pValue) {}
};
}

struct Callable_1405ACE30
{
    virtual void Destroy(int nFlags);
};

struct Holder_1407C4B00
{
    const void* pVtbl;                      // 0x00
    Lambda_1407C4B00 tLambda;               // 0x08

    __forceinline Holder_1407C4B00(Lambda_1407C4B00&& t) : pVtbl(g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_00000001417541D8;
    }
};

struct Storage_1405ACE30
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405ACE30* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405ACE30(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1407C4B00&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405ACE30*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405ACE30*)new (pAllocator->Allocate(sizeof(Holder_1407C4B00), 8)) Holder_1407C4B00(std::move(t));
    }
};

struct Job_1405ACE30
{
    void** pVtbl;                           // 0x00
    Storage_1405ACE30 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405ACE30(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_1407C4B00&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedPointer_00000001406DAFE0
{
    Job_1405ACE30* pShared;                 // 0x00

    SharedPointer_00000001406DAFE0(Job_1405ACE30* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
};

struct Task_1407C4B00
{
    SharedPtr_000000014054B4E0 tTarget;     // 0x00
    void* pValue;                           // 0x10
};

// The task as a by-value argument: its reference is dropped here, through the count it holds.
struct Argument_1407C4B00 : Task_1407C4B00
{
    __forceinline ~Argument_1407C4B00()
    {
        RefCount_0000000140847080* pCount = tTarget.pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) - 1 == 0)
                pCount->DeleteThis();
        }
        tTarget.pRefCount = nullptr;
    }
};

// 0x00000001407C4B00
SharedPointer_00000001406DAFE0 sub_00000001407C4B00(Argument_1407C4B00 tTask)
{
    Pools* pPools = sub_00000001407C14D0();
    Lambda_1407C4B00 tLambda(tTask.tTarget, tTask.pValue);
    SharedPointer_00000001406DAFE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1405ACE30), 8)) Job_1405ACE30(&pPools->tAllocator));
    tJob.pShared->n2B = 1;
    tJob.pShared->tCallable.Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 1);
    return tJob;
}
