// iblis: std:c++17
// Looks the unit up; unless it is already in state 4 or flagged, queues a job that holds a reference to it.
// Returns another reference to the unit, or null when there is none.
#include <atomic>
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_140750900;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* const g_000000014164F298[];   // 0x000000014164F298

struct Shared_00000001405CFB20
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    // An atomic load between the compiler barriers of its header.
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void Release(Shared_00000001405CFB20* pShared);   // 0x00000001405D3480
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Shared_00000001405CFB20* pShared;       // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    RefPtr(RefPtr&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    ~RefPtr()
    {
        if (pShared)
            Release(pShared);
    }
};

struct Lookup_1405C9C50
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
struct Table_1405BBAA0
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_1405C9C50 sub_00000001405C9C50();   // 0x00000001405C9C50
    RefPtr sub_00000001405BBAA0();
};

struct Lambda_1405BBAA0
{
    RefPtr tShared;                         // 0x00

    Lambda_1405BBAA0(const RefPtr& t) : tShared(t) {}
    Lambda_1405BBAA0(const Lambda_1405BBAA0& t) : tShared(t.tShared) {}
    Lambda_1405BBAA0(Lambda_1405BBAA0&& t) : tShared(std::move(t.tShared)) {}
};

struct Callable_1405BBAA0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405BBAA0
{
    const void* pVtbl;                      // 0x00
    Lambda_1405BBAA0 tLambda;               // 0x08

    Holder_1405BBAA0(Lambda_1405BBAA0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014164F298;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_1405BBAA0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405BBAA0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405BBAA0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(Lambda_1405BBAA0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405BBAA0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_1405BBAA0*)new (aInline) Holder_1405BBAA0(std::move(t));
    }
};

struct Job_1405BBAA0
{
    void** pVtbl;                           // 0x00
    Storage_1405BBAA0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405BBAA0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    void Set(Lambda_1405BBAA0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct JobPointer
{
    Job_1405BBAA0* pShared;                 // 0x00

    JobPointer(Job_1405BBAA0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_1405BBAA0 tLambda)
{
    JobPointer tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405BBAA0), 8)) Job_1405BBAA0(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 0);
}

// 0x00000001405BBAA0
RefPtr Table_1405BBAA0::sub_00000001405BBAA0()
{
    const Lookup_1405C9C50 tFound = sub_00000001405C9C50();
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        Lambda_1405BBAA0 tLambda(tFound.tShared);
        Pools* pPools = sub_0000000140750C80();
        Submit(pPools, tLambda);
    }
    return tFound.tShared;
}
