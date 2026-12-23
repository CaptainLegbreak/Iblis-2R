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
struct Lambda_1405BED90;
struct JobPointer_1405BED90;
struct Pools_1405BED90
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1405BED90 Submit(Lambda_1405BED90&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
struct Global_1407C14D0;
Global_1407C14D0* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417395B0[];   // 0x00000001417395B0

struct RefCount_1405BED90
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
struct Shared_1405BED90
{
    void* p;                                // 0x00
    RefCount_1405BED90* pRep;               // 0x08

    __forceinline Shared_1405BED90(const Shared_1405BED90& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_000000014054B4E0;
__declspec(noalias) void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

struct Lambda_1405BED90
{
    // Moved along.
    struct Taken
    {
        void* p;                            // 0x00
        void* pRep;                         // 0x08

        __forceinline Taken(Taken&& t) : p(t.p), pRep(t.pRep) { t.p = nullptr; t.pRep = nullptr; }
    } tFirst;                               // 0x00
    // Copied: the shared object's use count goes up.
    Shared_1405BED90 tSecond;                // 0x10

    __forceinline Lambda_1405BED90(Lambda_1405BED90&& t) : tFirst(static_cast<Taken&&>(t.tFirst)), tSecond(t.tSecond) {}
    ~Lambda_1405BED90() { sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(this)); }
};

struct Callable_1405BED90
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405BED90
{
    const void* pVtbl;                      // 0x00
    Lambda_1405BED90 tLambda;               // 0x08

    __forceinline Holder_1405BED90(Lambda_1405BED90&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(static_cast<Lambda_1405BED90&&>(t))
    {
        pVtbl = g_00000001417395B0;
    }
};

struct Storage_1405BED90
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405BED90* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405BED90(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1405BED90&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405BED90*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405BED90*)new (pAllocator->Allocate(sizeof(Holder_1405BED90), 8)) Holder_1405BED90(static_cast<Lambda_1405BED90&&>(t));
    }
};

struct Job_1405BED90
{
    void** pVtbl;                           // 0x00
    Storage_1405BED90 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    void SetFlag(int nValue) { n2B = nValue; }
    Job_1405BED90(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_1405BED90
{
    Job_1405BED90* pShared;                 // 0x00

    JobPointer_1405BED90(Job_1405BED90* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1405BED90(const JobPointer_1405BED90&);
    ~JobPointer_1405BED90();
};

// 0x00000001405BED90
JobPointer_1405BED90 Pools_1405BED90::Submit(Lambda_1405BED90&& tLambda)
{
    JobPointer_1405BED90 tJob(new (reinterpret_cast<Pools_1405BED90*>(sub_00000001407C14D0())->Allocate(sizeof(Job_1405BED90), 8)) Job_1405BED90(&tAllocator));
    tJob.pShared->SetFlag(1);
    {
        Lambda_1405BED90 t(static_cast<Lambda_1405BED90&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_1405BED90&&>(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 0);
    return tJob;
}
