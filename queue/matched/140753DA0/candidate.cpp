// iblis: std:c++17
// Queues a job that runs a handler for the given object: the handler, its shared state included, is copied into the job.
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
extern void* g_0000000141667390[];   // 0x0000000141667390

struct RefCount_140753DA0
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

struct Shared_140753DA0
{
    void* p;                                // 0x00
    RefCount_140753DA0* pRep;               // 0x08

    __forceinline Shared_140753DA0(const Shared_140753DA0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline Shared_140753DA0(Shared_140753DA0&& t) : p(t.p), pRep(t.pRep)
    {
        t.p = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared_140753DA0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Handler_140753DA0
{
    Shared_140753DA0 tState;                // 0x00
    void* pValue;                           // 0x10
};

struct Lambda_140753DA0
{
    void* pObject;                          // 0x00
    Handler_140753DA0 tHandler;             // 0x08
};

struct Callable_140753DA0
{
    virtual void Destroy(int nFlags);
};

struct Holder_140753DA0
{
    void** pVtbl;                           // 0x00
    Lambda_140753DA0 tLambda;               // 0x08

    __forceinline Holder_140753DA0(Lambda_140753DA0&& t) : tLambda(static_cast<Lambda_140753DA0&&>(t))
    {
        pVtbl = g_0000000141667390;
    }
};

struct Storage_140753DA0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140753DA0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140753DA0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140753DA0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140753DA0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140753DA0*)new (pAllocator->Allocate(sizeof(Holder_140753DA0), 8)) Holder_140753DA0(static_cast<Lambda_140753DA0&&>(t));
    }
};

struct Job_140753DA0
{
    void** pVtbl;                           // 0x00
    Storage_140753DA0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140753DA0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_140753DA0
{
    Job_140753DA0* pShared;                 // 0x00

    JobPointer_140753DA0(Job_140753DA0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_140753DA0(const JobPointer_140753DA0&);
    ~JobPointer_140753DA0();
};

__forceinline JobPointer_140753DA0 Submit(Pools* pPools, Lambda_140753DA0&& tLambda, int nPriority)
{
    JobPointer_140753DA0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_140753DA0), 8)) Job_140753DA0(&pPools->tAllocator));
    tJob.pShared->n2B = 1;
    tJob.pShared->tCallable.Set(static_cast<Lambda_140753DA0&&>(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
    return tJob;
}

// 0x0000000140753DA0
JobPointer_140753DA0 sub_0000000140753DA0(void* pObject, Handler_140753DA0 tHandler)
{
    Pools* pPools = sub_0000000140750C80();
    return Submit(pPools, Lambda_140753DA0{ pObject, tHandler }, 1);
}
