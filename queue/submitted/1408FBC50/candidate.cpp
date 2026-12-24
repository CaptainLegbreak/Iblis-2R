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

struct Queue_1407C1130;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
    void Free(void* pMemory) { tAllocator.Free(pMemory); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern void* g_000000014175C020[];   // 0x000000014175C020

struct Scheduler_1408FBC50;
struct Lambda_1408FBC50
{
    unsigned long long nSlot;               // 0x00
    Scheduler_1408FBC50* pScheduler;        // 0x08
};

struct Callable_1408FBC50
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408FBC50
{
    const void* pVtbl;                      // 0x00
    Lambda_1408FBC50 tLambda;               // 0x08

    __forceinline Holder_1408FBC50(Lambda_1408FBC50&& t) : tLambda(static_cast<Lambda_1408FBC50&&>(t))
    {
        pVtbl = g_000000014175C020;
    }
};

struct Storage_1408FBC50
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408FBC50* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408FBC50(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1408FBC50&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408FBC50*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1408FBC50*)new (pAllocator->Allocate(sizeof(Holder_1408FBC50), 8)) Holder_1408FBC50(static_cast<Lambda_1408FBC50&&>(t));
    }
};

struct Link_1408FBC50
{
    void* pNext;                            // 0x00
    void* pPrev;                            // 0x08
    Link_1408FBC50() { pPrev = nullptr; pNext = nullptr; }
};

struct State_1408FBC50
{
    short nRefs;                            // 0x00
    char n2A;                               // 0x02
    char n2B;                               // 0x03
    State_1408FBC50() = default;
    State_1408FBC50(short nRefsIn, char n2AIn, char n2BIn) : nRefs(nRefsIn), n2A(n2AIn), n2B(n2BIn) {}
};

struct Job_1408FBC50
{
    const void* pVtbl;                       // 0x00
    Storage_1408FBC50 tCallable;            // 0x08
    State_1408FBC50 tState;                 // 0x28
    Link_1408FBC50 tLink;                   // 0x30
    char pad40[8];

    void Destroy(int nFlags) { ((Callable_1408FBC50*)this)->Destroy(nFlags); }
    Job_1408FBC50(PoolAllocator* p) : tCallable(p), tState(State_1408FBC50(0, 0, 1))
    {
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_1408FBC50
{
    Job_1408FBC50* pShared;                 // 0x00

    JobPointer_1408FBC50(Job_1408FBC50* p) : pShared(p) { _InterlockedExchangeAdd16(&pShared->tState.nRefs, 1); }
    ~JobPointer_1408FBC50()
    {
        if (_InterlockedExchangeAdd16(&pShared->tState.nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->Free(pShared);
        }
    }
};

struct Slot_1408FBC50
{
    char pad000[0x18];
    unsigned int nNeedA;                    // 0x18
    unsigned int nNeedB;                    // 0x1C
    char pad020[0x188 - 0x20];
};

struct Scheduler_1408FBC50
{
    Slot_1408FBC50 aSlots[32];              // 0x0000
    unsigned long long nSlots;              // 0x3100
    char pad3108[0x3320 - 0x3108];
    std::atomic<unsigned int> nHaveB;       // 0x3320
    std::atomic<unsigned int> nReady;       // 0x3324
    std::atomic<unsigned int> nHaveA;       // 0x3328
};

// 0x00000001408FBC50
void sub_00000001408FBC50(Scheduler_1408FBC50* pScheduler)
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

        Pools* pPools = sub_00000001407C14D0();
        Lambda_1408FBC50 tRun = { i, pScheduler };
        JobPointer_1408FBC50 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1408FBC50), 8)) Job_1408FBC50(&pPools->tAllocator));
        tJob.pShared->tState.n2B = 1;
        tJob.pShared->tCallable.Set(static_cast<Lambda_1408FBC50&&>(tRun));
        sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 2);
    }
}
