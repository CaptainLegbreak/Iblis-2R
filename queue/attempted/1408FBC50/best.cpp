// Hands each ready worker slot whose flag requirements are met a new job that runs it.

extern "C" long _InterlockedAnd(long volatile* pValue, long nMask);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedAnd, _InterlockedExchangeAdd16)

struct Allocator_1408FBC50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_1407C1130;
struct Job_1407C1130;

struct Pools_1408FBC50
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    Allocator_1408FBC50 tAllocator;         // 0x1A8
};

Pools_1408FBC50* sub_00000001407C14D0();   // 0x00000001407C14D0
// iblis: differs the pool global, seen through its queue and allocator members
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* const g_0000000141717C38[];   // 0x0000000141717C38
extern void* const g_000000014175C020[];   // 0x000000014175C020

struct Scheduler_1408FBC50;

struct Capture_1408FBC50
{
    unsigned long long nSlot;
    Scheduler_1408FBC50* pScheduler;
};

struct Callable_1408FBC50
{
    void* const* vftable;                   // 0x00
    Capture_1408FBC50 tCapture;             // 0x08
};

template <class F>
inline void SetCallable_1408FBC50(struct Job_1408FBC50* pJob, F tFunc);

struct Link_1408FBC50
{
    Link_1408FBC50* pNext;
    Link_1408FBC50* pPrev;
};

struct Job_1408FBC50
{
    void* const* vftable;                   // 0x00
    Allocator_1408FBC50* pAllocator;        // 0x08
    Callable_1408FBC50* pCallable;          // 0x10
    char aBuffer[0x10];                     // 0x18
    union
    {
        int nState;                         // 0x28
        struct
        {
            short volatile nReferences;     // 0x28
            unsigned char b2A;              // 0x2A
            unsigned char bQueued;          // 0x2B
        };
    };
    Link_1408FBC50 tLink;                   // 0x30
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
    unsigned int volatile nHaveB;                // 0x3320
    long volatile nReady;                   // 0x3324
    unsigned int volatile nHaveA;                // 0x3328
};

typedef void (*Destroy_1408FBC50)(void* pThis, int nFlags);
typedef void* (*Allocate_1408FBC50)(void* pThis, unsigned long long nSize, unsigned long long nAlign);

template <class F>
inline void SetCallable_1408FBC50(Job_1408FBC50* pJob, F tFunc)
{
    if (pJob->pCallable)
    {
        ((Destroy_1408FBC50)pJob->pCallable->vftable[0])(pJob->pCallable, 0);
        if (pJob->pCallable != (Callable_1408FBC50*)pJob->aBuffer)
            pJob->pAllocator->Free(pJob->pCallable);
        pJob->pCallable = nullptr;
    }
    Callable_1408FBC50* pCallable = (Callable_1408FBC50*)pJob->pAllocator->Allocate(0x18, 8);
    pCallable->tCapture = tFunc;
    pCallable->vftable = g_000000014175C020;
    pJob->pCallable = pCallable;
}

// 0x00000001408FBC50
void sub_00000001408FBC50(Scheduler_1408FBC50* pScheduler)
{
    for (unsigned long long i = 0; i < pScheduler->nSlots; ++i)
    {
        long nBit = 1 << i;
        if (!(pScheduler->nReady & nBit))
            continue;
        Slot_1408FBC50* pSlot = &pScheduler->aSlots[i];
        unsigned int nHaveA = pScheduler->nHaveA;
        if ((pSlot->nNeedA & nHaveA) != pSlot->nNeedA)
            continue;
        unsigned int nHaveB = pScheduler->nHaveB;
        if ((pSlot->nNeedB & nHaveB) != pSlot->nNeedB)
            continue;
        if (!(_InterlockedAnd(&pScheduler->nReady, ~nBit) & nBit))
            continue;

        Pools_1408FBC50* pPools = sub_00000001407C14D0();
        Capture_1408FBC50 tCapture;
        tCapture.nSlot = i;
        tCapture.pScheduler = pScheduler;

        Allocator_1408FBC50* pAllocator = &sub_00000001407C14D0()->tAllocator;
        Allocate_1408FBC50* pVtable = *(Allocate_1408FBC50**)pAllocator;
        Job_1408FBC50* pJob = (Job_1408FBC50*)pVtable[1](pAllocator, 0x48, 8);
        pJob->pAllocator = &pPools->tAllocator;
        pJob->pCallable = nullptr;
        pJob->nState = 0x1000000;
        pJob->tLink.pPrev = nullptr;
        pJob->tLink.pNext = nullptr;
        pJob->vftable = g_0000000141717C38;
        _InterlockedExchangeAdd16(&pJob->nReferences, 1);
        pJob->bQueued = 1;

        SetCallable_1408FBC50(pJob, tCapture);

        sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)pJob, 2);

        if (_InterlockedExchangeAdd16(&pJob->nReferences, -1) == 1)
        {
            ((Destroy_1408FBC50)pJob->vftable[0])(pJob, 0);
            sub_00000001407C14D0()->tAllocator.Free(pJob);
        }
    }
}
