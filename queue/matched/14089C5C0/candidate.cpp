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

struct Queue_140750900;
struct Lambda_14089C5C0;
struct JobPointer_14089C5C0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_14089C5C0 Submit(Lambda_14089C5C0&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166F558[];   // 0x000000014166F558

struct RefCount_14089C5C0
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
struct Shared_14089C5C0
{
    void* p;                                // 0x00
    RefCount_14089C5C0* pRep;               // 0x08

    __forceinline Shared_14089C5C0(const Shared_14089C5C0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_14089B420;
__declspec(noalias) void sub_000000014089B420(Object_14089B420* pThis);   // 0x000000014089B420

struct Lambda_14089C5C0
{
    void* pOwned;                           // 0x00, moved along
    Shared_14089C5C0 tShared;                // 0x08, copied: the shared object's use count goes up
    int nValue;                             // 0x18

    __forceinline Lambda_14089C5C0(Lambda_14089C5C0&& t) : pOwned(t.pOwned), tShared((t.pOwned = nullptr, t.tShared)), nValue(t.nValue) { }
    static __forceinline void* Take(void*& p) { void* pOld = p; p = nullptr; return pOld; }
    ~Lambda_14089C5C0() { sub_000000014089B420(reinterpret_cast<Object_14089B420*>(this)); }
};

struct Callable_14089C5C0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14089C5C0
{
    const void* pVtbl;                      // 0x00
    Lambda_14089C5C0 tLambda;               // 0x08

    __forceinline Holder_14089C5C0(Lambda_14089C5C0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(static_cast<Lambda_14089C5C0&&>(t))
    {
        pVtbl = g_000000014166F558;
    }
};

struct Storage_14089C5C0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14089C5C0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14089C5C0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14089C5C0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14089C5C0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14089C5C0*)new (pAllocator->Allocate(sizeof(Holder_14089C5C0), 8)) Holder_14089C5C0(static_cast<Lambda_14089C5C0&&>(t));
    }
};

struct Job_14089C5C0
{
    void** pVtbl;                           // 0x00
    Storage_14089C5C0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14089C5C0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_14089C5C0
{
    Job_14089C5C0* pShared;                 // 0x00

    JobPointer_14089C5C0(Job_14089C5C0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_14089C5C0(const JobPointer_14089C5C0&);
    ~JobPointer_14089C5C0();
};

// 0x000000014089C5C0
JobPointer_14089C5C0 Pools::Submit(Lambda_14089C5C0&& tLambda)
{
    JobPointer_14089C5C0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14089C5C0), 8)) Job_14089C5C0(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_14089C5C0 t(static_cast<Lambda_14089C5C0&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_14089C5C0&&>(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 0);
    return tJob;
}
