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
extern const void* g_00000001416673C0[];   // 0x00000001416673C0

struct RefCount_1407544D0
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

struct Shared_1407544D0
{
    void* p;                                // 0x00
    RefCount_1407544D0* pRep;               // 0x08

    __forceinline Shared_1407544D0(const Shared_1407544D0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline Shared_1407544D0(Shared_1407544D0&& t) : p(t.p), pRep(t.pRep)
    {
        t.p = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared_1407544D0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Handler_1407544D0
{
    Shared_1407544D0 tState;                // 0x00
    void* pValue;                           // 0x10
};

struct Lambda_1407544D0
{
    Handler_1407544D0 tHandler;             // 0x00
};

struct Callable_1407544D0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1407544D0
{
    void** pVtbl;                           // 0x00
    Lambda_1407544D0 tLambda;               // 0x08

    __forceinline Holder_1407544D0(Lambda_1407544D0&& t) : tLambda(static_cast<Lambda_1407544D0&&>(t))
    {
        pVtbl = ((void**)g_00000001416673C0);
    }
};

struct Storage_1407544D0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407544D0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407544D0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1407544D0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407544D0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407544D0*)new (pAllocator->Allocate(sizeof(Holder_1407544D0), 8)) Holder_1407544D0(static_cast<Lambda_1407544D0&&>(t));
    }
};

struct Job_1407544D0
{
    void** pVtbl;                           // 0x00
    Storage_1407544D0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407544D0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_1407544D0
{
    Job_1407544D0* pShared;                 // 0x00

    JobPointer_1407544D0(Job_1407544D0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1407544D0(const JobPointer_1407544D0&);
    ~JobPointer_1407544D0();
};

__forceinline JobPointer_1407544D0 Submit(Pools* pPools, Lambda_1407544D0&& tLambda, int nPriority)
{
    JobPointer_1407544D0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1407544D0), 8)) Job_1407544D0(&pPools->tAllocator));
    tJob.pShared->n2B = 1;
    tJob.pShared->tCallable.Set(static_cast<Lambda_1407544D0&&>(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
    return tJob;
}

// 0x00000001407544D0
JobPointer_1407544D0 sub_00000001407544D0(Handler_1407544D0 tHandler)
{
    Pools* pPools = sub_0000000140750C80();
    return Submit(pPools, Lambda_1407544D0{ tHandler }, 1);
}
