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
struct Lambda_1407BC0D0;
struct JobPointer_1407BC0D0;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1407BC0D0 Submit_1407BC0D0(Lambda_1407BC0D0&& tLambda);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141753618[];   // 0x0000000141753618

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1407BC0D0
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
struct Shared_1407BC0D0
{
    void* p;                                // 0x00
    RefCount_1407BC0D0* pRep;               // 0x08

    __forceinline Shared_1407BC0D0(Shared_1407BC0D0&& t) : p(t.p), pRep(t.pRep)
    {
        t.p = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared_1407BC0D0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Lambda_1407BC0D0
{
    Shared_1407BC0D0 tShared;                // 0x00
    int nValue;                             // 0x10
    String_1402A5050 tName;                 // 0x18

    __forceinline Lambda_1407BC0D0(Lambda_1407BC0D0&& t) : tShared(static_cast<Shared_1407BC0D0&&>(t.tShared)), nValue(t.nValue), tName(static_cast<String_1402A5050&&>(t.tName)) { }
};

struct Callable_1407BC0D0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1407BC0D0
{
    const void* pVtbl;                      // 0x00
    Lambda_1407BC0D0 tLambda;               // 0x08

    __forceinline Holder_1407BC0D0(Lambda_1407BC0D0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(static_cast<Lambda_1407BC0D0&&>(t))
    {
        pVtbl = g_0000000141753618;
    }
};

struct Storage_1407BC0D0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407BC0D0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407BC0D0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1407BC0D0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407BC0D0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407BC0D0*)new (pAllocator->Allocate(sizeof(Holder_1407BC0D0), 8)) Holder_1407BC0D0(static_cast<Lambda_1407BC0D0&&>(t));
    }
};

struct Job_1407BC0D0
{
    void** pVtbl;                           // 0x00
    Storage_1407BC0D0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407BC0D0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
};

struct JobPointer_1407BC0D0
{
    Job_1407BC0D0* pShared;                 // 0x00

    JobPointer_1407BC0D0(Job_1407BC0D0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1407BC0D0(const JobPointer_1407BC0D0&);
    ~JobPointer_1407BC0D0();
};

// 0x00000001407BC0D0
JobPointer_1407BC0D0 Pools::Submit_1407BC0D0(Lambda_1407BC0D0&& tLambda)
{
    JobPointer_1407BC0D0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1407BC0D0), 8)) Job_1407BC0D0(&tAllocator));
    tJob.pShared->n2B = 2;
    {
        Lambda_1407BC0D0 t(static_cast<Lambda_1407BC0D0&&>(tLambda));
        tJob.pShared->tCallable.Set(static_cast<Lambda_1407BC0D0&&>(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 0);
    return tJob;
}
