// iblis: std:c++17
// Queues a job that runs the given callable, which goes into the job by way of a copy of its own.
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
struct Lambda_14090DBE0;
struct JobPointer_14090DBE0;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_14090DBE0 Submit(Lambda_14090DBE0&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175C760[];   // 0x000000014175C760

struct RefCount_14090DBE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
};

// A shared reference; what holds it releases it in its own destructor.
struct Shared_14090DBE0
{
    void* p;                                // 0x00
    RefCount_14090DBE0* pRep;               // 0x08

    __forceinline Shared_14090DBE0(const Shared_14090DBE0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_14090CA40;
__declspec(noalias) void sub_000000014090CA40(Object_14090CA40* pThis);   // 0x000000014090CA40

struct Lambda_14090DBE0
{
    void* pOwned;                           // 0x00, moved along
    Shared_14090DBE0 tShared;                // 0x08, copied: the shared object's use count goes up
    int nValue;                             // 0x18

    __forceinline Lambda_14090DBE0(Lambda_14090DBE0&& t) : pOwned(t.pOwned), tShared((t.pOwned = nullptr, t.tShared)), nValue(t.nValue) { }
    static __forceinline void* Take(void*& p) { void* pOld = p; p = nullptr; return pOld; }
    ~Lambda_14090DBE0() { sub_000000014090CA40(reinterpret_cast<Object_14090CA40*>(this)); }
};

struct Callable_14090DBE0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14090DBE0
{
    const void* pVtbl;                      // 0x00
    Lambda_14090DBE0 tLambda;               // 0x08

    __forceinline Holder_14090DBE0(Lambda_14090DBE0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(static_cast<Lambda_14090DBE0&&>(t))
    {
        pVtbl = g_000000014175C760;
    }
};

struct Storage_14090DBE0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14090DBE0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14090DBE0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14090DBE0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14090DBE0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14090DBE0*)new (pAllocator->Allocate(sizeof(Holder_14090DBE0), 8)) Holder_14090DBE0(static_cast<Lambda_14090DBE0&&>(t));
    }
};

struct Job_14090DBE0
{
    void** pVtbl;                           // 0x00
    Storage_14090DBE0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14090DBE0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_14090DBE0
{
    Job_14090DBE0* pShared;                 // 0x00

    JobPointer_14090DBE0(Job_14090DBE0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_14090DBE0(const JobPointer_14090DBE0&);
    ~JobPointer_14090DBE0();
};

// 0x000000014090DBE0
JobPointer_14090DBE0 Pools::Submit(Lambda_14090DBE0&& tLambda)
{
    JobPointer_14090DBE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14090DBE0), 8)) Job_14090DBE0(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_14090DBE0 t(static_cast<Lambda_14090DBE0&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_14090DBE0&&>(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 0);
    return tJob;
}
