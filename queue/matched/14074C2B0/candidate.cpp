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
struct Lambda_14074C2B0;
struct JobPointer_14074C2B0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_14074C2B0 Submit_14074C2B0(Lambda_14074C2B0&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_00000001416669E8[];   // 0x00000001416669E8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_14074C2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared reference that is moved along.
struct Shared_14074C2B0
{
    void* p;                                // 0x00
    RefCount_14074C2B0* pRep;               // 0x08

    __forceinline Shared_14074C2B0(Shared_14074C2B0&& t) : p(t.p), pRep(t.pRep)
    {
        t.p = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared_14074C2B0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct String_14025D300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    __forceinline ~String_14025D300()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Lambda_14074C2B0
{
    Shared_14074C2B0 tShared;                // 0x00
    int nValue;                             // 0x10
    String_14025D300 tName;                 // 0x18

    __forceinline Lambda_14074C2B0(Lambda_14074C2B0&& t) : tShared(static_cast<Shared_14074C2B0&&>(t.tShared)), nValue(t.nValue), tName(static_cast<String_14025D300&&>(t.tName)) { }
};

struct Callable_14074C2B0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14074C2B0
{
    const void* pVtbl;                      // 0x00
    Lambda_14074C2B0 tLambda;               // 0x08

    __forceinline Holder_14074C2B0(Lambda_14074C2B0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(static_cast<Lambda_14074C2B0&&>(t))
    {
        pVtbl = g_00000001416669E8;
    }
};

struct Storage_14074C2B0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14074C2B0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14074C2B0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14074C2B0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14074C2B0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14074C2B0*)new (pAllocator->Allocate(sizeof(Holder_14074C2B0), 8)) Holder_14074C2B0(static_cast<Lambda_14074C2B0&&>(t));
    }
};

struct Job_14074C2B0
{
    void** pVtbl;                           // 0x00
    Storage_14074C2B0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14074C2B0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
};

struct JobPointer_14074C2B0
{
    Job_14074C2B0* pShared;                 // 0x00

    JobPointer_14074C2B0(Job_14074C2B0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_14074C2B0(const JobPointer_14074C2B0&);
    ~JobPointer_14074C2B0();
};

// 0x000000014074C2B0
JobPointer_14074C2B0 Pools::Submit_14074C2B0(Lambda_14074C2B0&& tLambda)
{
    JobPointer_14074C2B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14074C2B0), 8)) Job_14074C2B0(&tAllocator));
    tJob.pShared->n2B = 2;
    {
        Lambda_14074C2B0 t(static_cast<Lambda_14074C2B0&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_14074C2B0&&>(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 0);
    return tJob;
}
