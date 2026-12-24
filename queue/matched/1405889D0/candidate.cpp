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
struct Lambda_1405889D0;
struct JobPointer_1405889D0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1405889D0 Submit_1405889D0(Lambda_1405889D0&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164E4F0[];   // 0x000000014164E4F0

struct RefCount_1405889D0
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
struct Shared_1405889D0
{
    void* p;                                // 0x00
    RefCount_1405889D0* pRep;               // 0x08

    __forceinline Shared_1405889D0(const Shared_1405889D0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_00000001404DCC80;
__declspec(noalias) void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

struct Lambda_1405889D0
{
    // Moved along.
    struct Taken
    {
        void* p;                            // 0x00
        void* pRep;                         // 0x08

        __forceinline Taken(Taken&& t) : p(t.p), pRep(t.pRep) { t.p = nullptr; t.pRep = nullptr; }
    } tFirst;                               // 0x00
    // Copied: the shared object's use count goes up.
    Shared_1405889D0 tSecond;                // 0x10

    __forceinline Lambda_1405889D0(Lambda_1405889D0&& t) : tFirst(static_cast<Taken&&>(t.tFirst)), tSecond(t.tSecond) {}
    ~Lambda_1405889D0() { sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(this)); }
};

struct Callable_1405889D0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405889D0
{
    const void* pVtbl;                      // 0x00
    Lambda_1405889D0 tLambda;               // 0x08

    __forceinline Holder_1405889D0(Lambda_1405889D0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(static_cast<Lambda_1405889D0&&>(t))
    {
        pVtbl = g_000000014164E4F0;
    }
};

struct Storage_1405889D0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405889D0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405889D0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1405889D0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405889D0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405889D0*)new (pAllocator->Allocate(sizeof(Holder_1405889D0), 8)) Holder_1405889D0(static_cast<Lambda_1405889D0&&>(t));
    }
};

struct Job_1405889D0
{
    void** pVtbl;                           // 0x00
    Storage_1405889D0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405889D0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_1405889D0
{
    Job_1405889D0* pShared;                 // 0x00

    JobPointer_1405889D0(Job_1405889D0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1405889D0(const JobPointer_1405889D0&);
    ~JobPointer_1405889D0();
};

// 0x00000001405889D0
JobPointer_1405889D0 Pools::Submit_1405889D0(Lambda_1405889D0&& tLambda)
{
    JobPointer_1405889D0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405889D0), 8)) Job_1405889D0(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_1405889D0 t(static_cast<Lambda_1405889D0&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_1405889D0&&>(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 0);
    return tJob;
}
