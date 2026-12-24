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
struct Lambda_140550320;
struct JobPointer_140550320;
struct Pools_140550320
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_140550320 Submit(Lambda_140550320&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
struct Global_140750C80;
Global_140750C80* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164C9F8[];   // 0x000000014164C9F8

struct RefCount_140550320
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
struct Shared_140550320
{
    void* p;                                // 0x00
    RefCount_140550320* pRep;               // 0x08

    __forceinline Shared_140550320(const Shared_140550320& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Object_00000001404DCC80;
__declspec(noalias) void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

struct Lambda_140550320
{
    // Moved along.
    struct Taken
    {
        void* p;                            // 0x00
        void* pRep;                         // 0x08

        __forceinline Taken(Taken&& t) : p(t.p), pRep(t.pRep) { t.p = nullptr; t.pRep = nullptr; }
    } tFirst;                               // 0x00
    // Copied: the shared object's use count goes up.
    Shared_140550320 tSecond;                // 0x10

    __forceinline Lambda_140550320(Lambda_140550320&& t) : tFirst(static_cast<Taken&&>(t.tFirst)), tSecond(t.tSecond) {}
    ~Lambda_140550320() { sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(this)); }
};

struct Callable_140550320
{
    virtual void Destroy(int nFlags);
};

struct Holder_140550320
{
    const void* pVtbl;                      // 0x00
    Lambda_140550320 tLambda;               // 0x08

    __forceinline Holder_140550320(Lambda_140550320&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(static_cast<Lambda_140550320&&>(t))
    {
        pVtbl = g_000000014164C9F8;
    }
};

struct Storage_140550320
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140550320* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140550320(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140550320&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140550320*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140550320*)new (pAllocator->Allocate(sizeof(Holder_140550320), 8)) Holder_140550320(static_cast<Lambda_140550320&&>(t));
    }
};

struct Job_140550320
{
    void** pVtbl;                           // 0x00
    Storage_140550320 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    void SetFlag(int nValue) { n2B = nValue; }
    Job_140550320(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_140550320
{
    Job_140550320* pShared;                 // 0x00

    JobPointer_140550320(Job_140550320* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_140550320(const JobPointer_140550320&);
    ~JobPointer_140550320();
};

// 0x0000000140550320
JobPointer_140550320 Pools_140550320::Submit(Lambda_140550320&& tLambda)
{
    JobPointer_140550320 tJob(new (reinterpret_cast<Pools_140550320*>(sub_0000000140750C80())->Allocate(sizeof(Job_140550320), 8)) Job_140550320(&tAllocator));
    tJob.pShared->SetFlag(1);
    {
        Lambda_140550320 t(static_cast<Lambda_140550320&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_140550320&&>(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 0);
    return tJob;
}
