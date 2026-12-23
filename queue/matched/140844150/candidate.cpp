// iblis: std:c++17
// Queues a job that runs the given callable, which goes into the job by way of a copy of its own.
#include <atomic>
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
struct Lambda_140844150;
struct JobPointer_140844150;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_140844150 Submit(Lambda_140844150&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141758E88[];   // 0x0000000141758E88

struct RefCount_140844150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            int nOld = nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140844150
{
    void* p;                                // 0x00
    RefCount_140844150* pRep;               // 0x08

    __forceinline Shared_140844150(const Shared_140844150& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_140844150()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Lambda_140844150
{
    int nValue;                             // 0x00
    Shared_140844150 tShared;               // 0x08
};

struct Callable_140844150
{
    virtual void Destroy(int nFlags);
};

struct Holder_140844150
{
    const void* pVtbl;                      // 0x00
    Lambda_140844150 tLambda;               // 0x08

    __forceinline Holder_140844150(Lambda_140844150&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(static_cast<Lambda_140844150&&>(t))
    {
        pVtbl = g_0000000141758E88;
    }
};

struct Storage_140844150
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140844150* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140844150(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140844150&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140844150*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140844150*)new (pAllocator->Allocate(sizeof(Holder_140844150), 8)) Holder_140844150(static_cast<Lambda_140844150&&>(t));
    }
};

struct Job_140844150
{
    void** pVtbl;                           // 0x00
    Storage_140844150 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140844150(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_140844150
{
    Job_140844150* pShared;                 // 0x00

    JobPointer_140844150(Job_140844150* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_140844150(const JobPointer_140844150&);
    ~JobPointer_140844150();
};

// 0x0000000140844150
JobPointer_140844150 Pools::Submit(Lambda_140844150&& tLambda)
{
    JobPointer_140844150 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140844150), 8)) Job_140844150(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_140844150 t(static_cast<Lambda_140844150&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_140844150&&>(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 1);
    return tJob;
}
