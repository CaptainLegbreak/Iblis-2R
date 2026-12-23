// iblis: std:c++17
// Queues a job that runs a handler: the handler, its shared state included, is copied into the job.
#include <atomic>
#include <new>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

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
extern const void* const g_00000001417541D8[];   // 0x00000001417541D8
// iblis: differs this unit's own view of the types; same registers and sizes

struct RefCount_1407C4B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            int nOld = nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_1407C4B00
{
    void* p;                                // 0x00
    RefCount_1407C4B00* pRep;               // 0x08

    __forceinline Shared_1407C4B00(const Shared_1407C4B00& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline Shared_1407C4B00(Shared_1407C4B00&& t) : p(t.p), pRep(t.pRep)
    {
        t.p = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared_1407C4B00()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Handler_1407C4B00
{
    Shared_1407C4B00 tState;                // 0x00
    void* pValue;                           // 0x10
};

// The queued job's body: it holds its own copy of the handler.
struct Lambda_1407C4B00
{
    Handler_1407C4B00 tHandler;             // 0x00
};

struct Callable_1407C4B00
{
    virtual void Destroy(int nFlags);
};

struct Holder_1407C4B00
{
    void** pVtbl;                           // 0x00
    Lambda_1407C4B00 tHandler;               // 0x08

    __forceinline Holder_1407C4B00(Lambda_1407C4B00&& t) : tHandler(static_cast<Lambda_1407C4B00&&>(t))
    {
        pVtbl = (void**)g_00000001417541D8;
    }
};

struct Storage_1407C4B00
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407C4B00* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407C4B00(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1407C4B00&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407C4B00*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407C4B00*)new (pAllocator->Allocate(sizeof(Holder_1407C4B00), 8)) Holder_1407C4B00(static_cast<Lambda_1407C4B00&&>(t));
    }
};

struct Job_1407C4B00
{
    void** pVtbl;                           // 0x00
    Storage_1407C4B00 tCallable;            // 0x08
    short nRefs;                            // 0x20
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407C4B00(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_1407C4B00
{
    Job_1407C4B00* pShared;                 // 0x00

    JobPointer_1407C4B00(Job_1407C4B00* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1407C4B00(const JobPointer_1407C4B00&);
    ~JobPointer_1407C4B00();
};

__forceinline JobPointer_1407C4B00 Submit(Pools* pPools, Lambda_1407C4B00&& tHandler, int nPriority)
{
    JobPointer_1407C4B00 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1407C4B00), 8)) Job_1407C4B00(&pPools->tAllocator));
    tJob.pShared->n2B = 1;
    tJob.pShared->tCallable.Set(static_cast<Lambda_1407C4B00&&>(tHandler));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
    return tJob;
}

// 0x00000001407C4B00
JobPointer_1407C4B00 sub_00000001407C4B00(Handler_1407C4B00 tHandler)
{
    Pools* pPools = sub_00000001407C14D0();
    return Submit(pPools, Lambda_1407C4B00{ tHandler }, 1);
}
