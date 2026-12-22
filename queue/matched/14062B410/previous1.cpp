// iblis: std:c++17
// Looks the unit up; unless it is already in state 4 or flagged, queues a job that holds a reference to it.
// Returns another reference to the unit, or null when there is none.
#include <atomic>
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
extern const void* const g_000000014173C658[];   // 0x000000014173C658

struct Shared_000000014063F490
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    // An atomic load between the compiler barriers of its header.
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void sub_0000000140642DF0(Shared_000000014063F490* pShared);   // 0x0000000140642DF0
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Shared_000000014063F490* pShared;       // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    RefPtr(RefPtr&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    ~RefPtr()
    {
        if (pShared)
            sub_0000000140642DF0(pShared);
    }
};

struct Lookup_1406395C0
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
struct Table_14062B410
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_1406395C0 sub_00000001406395C0();   // 0x00000001406395C0
    RefPtr sub_000000014062B410();
};

struct Lambda_14062B410
{
    RefPtr tShared;                         // 0x00

    Lambda_14062B410(const RefPtr& t) : tShared(t) {}
    Lambda_14062B410(const Lambda_14062B410& t) : tShared(t.tShared) {}
    Lambda_14062B410(Lambda_14062B410&& t) : tShared(std::move(t.tShared)) {}
};

struct Callable_14062B410
{
    virtual void Destroy(int nFlags);
};

struct Holder_14062B410
{
    const void* pVtbl;                      // 0x00
    Lambda_14062B410 tLambda;               // 0x08

    Holder_14062B410(Lambda_14062B410&& t) : pVtbl(g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014173C658;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_14062B410
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14062B410* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14062B410(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(Lambda_14062B410&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14062B410*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_14062B410*)new (aInline) Holder_14062B410(std::move(t));
    }
};

struct Job_14062B410
{
    void** pVtbl;                           // 0x00
    Storage_14062B410 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14062B410(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(Lambda_14062B410&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct JobPointer
{
    Job_14062B410* pShared;                 // 0x00

    JobPointer(Job_14062B410* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_14062B410 tLambda)
{
    JobPointer tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14062B410), 8)) Job_14062B410(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
}

// 0x000000014062B410
RefPtr Table_14062B410::sub_000000014062B410()
{
    const Lookup_1406395C0 tFound = sub_00000001406395C0();
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        Lambda_14062B410 tLambda(tFound.tShared);
        Pools* pPools = sub_00000001407C14D0();
        Submit(pPools, tLambda);
    }
    return tFound.tShared;
}
