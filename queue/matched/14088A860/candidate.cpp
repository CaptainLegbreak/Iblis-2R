// iblis: std:c++17
// Hands each ready worker slot whose flag requirements are met a new job that runs it.
#include <atomic>
#include <new>
#include <intrin.h>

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
    void Free(void* pMemory) { tAllocator.Free(pMemory); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern void* g_000000014166EE30[];   // 0x000000014166EE30

struct Scheduler_14088A860;
struct Lambda_14088A860
{
    unsigned long long nSlot;               // 0x00
    Scheduler_14088A860* pScheduler;        // 0x08
};

struct Callable_14088A860
{
    virtual void Destroy(int nFlags);
};

struct Holder_14088A860
{
    const void* pVtbl;                      // 0x00
    Lambda_14088A860 tLambda;               // 0x08

    __forceinline Holder_14088A860(Lambda_14088A860&& t) : tLambda(static_cast<Lambda_14088A860&&>(t))
    {
        pVtbl = g_000000014166EE30;
    }
};

struct Storage_14088A860
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14088A860* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14088A860(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14088A860&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14088A860*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14088A860*)new (pAllocator->Allocate(sizeof(Holder_14088A860), 8)) Holder_14088A860(static_cast<Lambda_14088A860&&>(t));
    }
};

struct Link_14088A860
{
    void* pNext;                            // 0x00
    void* pPrev;                            // 0x08
    Link_14088A860() { pPrev = nullptr; pNext = nullptr; }
};

struct State_14088A860
{
    short nRefs;                            // 0x00
    char n2A;                               // 0x02
    char n2B;                               // 0x03
    State_14088A860() = default;
    State_14088A860(short nRefsIn, char n2AIn, char n2BIn) : nRefs(nRefsIn), n2A(n2AIn), n2B(n2BIn) {}
};

struct Job_14088A860
{
    const void* pVtbl;                       // 0x00
    Storage_14088A860 tCallable;            // 0x08
    State_14088A860 tState;                 // 0x28
    Link_14088A860 tLink;                   // 0x30
    char pad40[8];

    void Destroy(int nFlags) { ((Callable_14088A860*)this)->Destroy(nFlags); }
    Job_14088A860(PoolAllocator* p) : tCallable(p), tState(State_14088A860(0, 0, 1))
    {
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_14088A860
{
    Job_14088A860* pShared;                 // 0x00

    JobPointer_14088A860(Job_14088A860* p) : pShared(p) { _InterlockedExchangeAdd16(&pShared->tState.nRefs, 1); }
    ~JobPointer_14088A860()
    {
        if (_InterlockedExchangeAdd16(&pShared->tState.nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_0000000140750C80()->Free(pShared);
        }
    }
};

struct Slot_14088A860
{
    char pad000[0x18];
    unsigned int nNeedA;                    // 0x18
    unsigned int nNeedB;                    // 0x1C
    char pad020[0x188 - 0x20];
};

struct Scheduler_14088A860
{
    Slot_14088A860 aSlots[32];              // 0x0000
    unsigned long long nSlots;              // 0x3100
    char pad3108[0x3320 - 0x3108];
    std::atomic<unsigned int> nHaveB;       // 0x3320
    std::atomic<unsigned int> nReady;       // 0x3324
    std::atomic<unsigned int> nHaveA;       // 0x3328
};

// 0x000000014088A860
void sub_000000014088A860(Scheduler_14088A860* pScheduler)
{
    for (unsigned long long i = 0; i < pScheduler->nSlots; ++i)
    {
        const unsigned int nBit = 1u << i;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (!(nBit & pScheduler->nReady))
            continue;
        if ((pScheduler->aSlots[i].nNeedA & pScheduler->nHaveA) != pScheduler->aSlots[i].nNeedA)
            continue;
        if ((pScheduler->aSlots[i].nNeedB & pScheduler->nHaveB) != pScheduler->aSlots[i].nNeedB)
            continue;
        if (!(pScheduler->nReady.fetch_and(~nBit) & nBit))
            continue;

        Pools* pPools = sub_0000000140750C80();
        Lambda_14088A860 tRun = { i, pScheduler };
        JobPointer_14088A860 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14088A860), 8)) Job_14088A860(&pPools->tAllocator));
        tJob.pShared->tState.n2B = 1;
        tJob.pShared->tCallable.Set(static_cast<Lambda_14088A860&&>(tRun));
        sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 2);
    }
}
