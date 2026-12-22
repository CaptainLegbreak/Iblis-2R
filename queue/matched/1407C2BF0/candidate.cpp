// iblis: std:c++17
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
struct PoolAllocatorTable_1407C2BF0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(PoolAllocator* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign)
    {
        PoolAllocator* o_pAllocator = &tAllocator;
        PoolAllocator*& pAllocator = o_pAllocator;
        PoolAllocatorTable_1407C2BF0* pTable = *(PoolAllocatorTable_1407C2BF0**)pAllocator;
        return pTable->pfnAllocate(pAllocator, nSize, nAlign);
    }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* g_0000000141754130[];   // 0x0000000141754130

struct Callable_1407C2BF0
{
    virtual void Destroy(int nFlags);
};

// The job's lambda: it captures two pointers.
struct Lambda_1407C2BF0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};
struct Holder_1407C2BF0
{
    const void** pVtbl;                     // 0x00
    Lambda_1407C2BF0 tLambda;               // 0x08

    Holder_1407C2BF0(const Lambda_1407C2BF0& t) : tLambda(t)
    {
        pVtbl = g_0000000141754130;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

// Holds the callable inline when it fits, otherwise in a block from the pool.
struct Storage_1407C2BF0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407C2BF0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407C2BF0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1407C2BF0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407C2BF0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407C2BF0*)new (pAllocator->Allocate(sizeof(Holder_1407C2BF0), 8)) Holder_1407C2BF0(t);
    }
};

struct Job_1407C2BF0
{
    void** pVtbl;                           // 0x00
    Storage_1407C2BF0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407C2BF0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(const Lambda_1407C2BF0& t)
    {
        n2B = 2;
        tCallable.Set(t);
    }
};

struct JobPtr_1407C2BF0
{
    Job_1407C2BF0* pShared;                 // 0x00

    JobPtr_1407C2BF0(Job_1407C2BF0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPtr_1407C2BF0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

// Queues a job that runs a two-pointer lambda.
// 0x00000001407C2BF0
void sub_00000001407C2BF0(void* pUnused, void* pFirst, void* pSecond)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        Pools* pPools = sub_00000001407C14D0();
        Lambda_1407C2BF0 tLambda = { pFirst, pSecond };
        JobPtr_1407C2BF0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1407C2BF0), 8)) Job_1407C2BF0(&pPools->tAllocator));
        tJob.pShared->Set(tLambda);
        sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
    }();
    }
