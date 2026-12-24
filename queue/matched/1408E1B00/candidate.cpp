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
struct Lambda_1408E1B00;
struct JobPointer_1408E1B00;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1408E1B00 Submit(Lambda_1408E1B00&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_0000000141671188[];   // 0x0000000141671188

struct RefCount_1408E1B00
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
struct Shared_1408E1B00
{
    void* p;                                // 0x00
    RefCount_1408E1B00* pRep;               // 0x08

    __forceinline Shared_1408E1B00(const Shared_1408E1B00& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_1408E1A70;
__declspec(noalias) void sub_00000001408E1A70(Object_1408E1A70* pThis);   // 0x00000001408E1A70
// iblis: differs the destructor as a plain function, so that it can say that it keeps no pointer to the object

struct Lambda_1408E1B00
{
    void* pOwned;                           // 0x00, moved along
    Shared_1408E1B00 tShared;                // 0x08, copied: the shared object's use count goes up
    void* pItem;                            // 0x18, moved along

    __forceinline Lambda_1408E1B00(Lambda_1408E1B00&& t) : pOwned(t.pOwned), tShared((t.pOwned = nullptr, t.tShared)), pItem(t.pItem) { t.pItem = nullptr; }
    static __forceinline void* Take(void*& p) { void* pOld = p; p = nullptr; return pOld; }
    ~Lambda_1408E1B00() { sub_00000001408E1A70(reinterpret_cast<Object_1408E1A70*>(this)); }
};

struct Callable_1408E1B00
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408E1B00
{
    const void* pVtbl;                      // 0x00
    Lambda_1408E1B00 tLambda;               // 0x08

    __forceinline Holder_1408E1B00(Lambda_1408E1B00&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(static_cast<Lambda_1408E1B00&&>(t))
    {
        pVtbl = g_0000000141671188;
    }
};

struct Storage_1408E1B00
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408E1B00* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408E1B00(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1408E1B00&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408E1B00*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1408E1B00*)new (pAllocator->Allocate(sizeof(Holder_1408E1B00), 8)) Holder_1408E1B00(static_cast<Lambda_1408E1B00&&>(t));
    }
};

struct Job_1408E1B00
{
    void** pVtbl;                           // 0x00
    Storage_1408E1B00 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1408E1B00(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_1408E1B00
{
    Job_1408E1B00* pShared;                 // 0x00

    JobPointer_1408E1B00(Job_1408E1B00* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1408E1B00(const JobPointer_1408E1B00&);
    ~JobPointer_1408E1B00();
};

// 0x00000001408E1B00
JobPointer_1408E1B00 Pools::Submit(Lambda_1408E1B00&& tLambda)
{
    JobPointer_1408E1B00 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1408E1B00), 8)) Job_1408E1B00(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_1408E1B00 t(static_cast<Lambda_1408E1B00&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_1408E1B00&&>(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 0);
    return tJob;
}
