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
struct Lambda_140954810;
struct JobPointer_140954810;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_140954810 Submit(Lambda_140954810&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175E370[];   // 0x000000014175E370

struct RefCount_140954810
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
struct Shared_140954810
{
    void* p;                                // 0x00
    RefCount_140954810* pRep;               // 0x08

    __forceinline Shared_140954810(const Shared_140954810& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_140954780;
__declspec(noalias) void sub_0000000140954780(Object_140954780* pThis);   // 0x0000000140954780
// iblis: differs the destructor as a plain function, so that it can say that it keeps no pointer to the object

struct Lambda_140954810
{
    void* pOwned;                           // 0x00, moved along
    Shared_140954810 tShared;                // 0x08, copied: the shared object's use count goes up
    void* pItem;                            // 0x18, moved along

    __forceinline Lambda_140954810(Lambda_140954810&& t) : pOwned(t.pOwned), tShared((t.pOwned = nullptr, t.tShared)), pItem(t.pItem) { t.pItem = nullptr; }
    static __forceinline void* Take(void*& p) { void* pOld = p; p = nullptr; return pOld; }
    ~Lambda_140954810() { sub_0000000140954780(reinterpret_cast<Object_140954780*>(this)); }
};

struct Callable_140954810
{
    virtual void Destroy(int nFlags);
};

struct Holder_140954810
{
    const void* pVtbl;                      // 0x00
    Lambda_140954810 tLambda;               // 0x08

    __forceinline Holder_140954810(Lambda_140954810&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(static_cast<Lambda_140954810&&>(t))
    {
        pVtbl = g_000000014175E370;
    }
};

struct Storage_140954810
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140954810* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140954810(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140954810&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140954810*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140954810*)new (pAllocator->Allocate(sizeof(Holder_140954810), 8)) Holder_140954810(static_cast<Lambda_140954810&&>(t));
    }
};

struct Job_140954810
{
    void** pVtbl;                           // 0x00
    Storage_140954810 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140954810(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_140954810
{
    Job_140954810* pShared;                 // 0x00

    JobPointer_140954810(Job_140954810* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_140954810(const JobPointer_140954810&);
    ~JobPointer_140954810();
};

// 0x0000000140954810
JobPointer_140954810 Pools::Submit(Lambda_140954810&& tLambda)
{
    JobPointer_140954810 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140954810), 8)) Job_140954810(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_140954810 t(static_cast<Lambda_140954810&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_140954810&&>(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 0);
    return tJob;
}
