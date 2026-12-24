// iblis: std:c++17
// Queues a job that runs a callable made from the arguments.
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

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
extern void* g_0000000141650100[];   // 0x0000000141650100

struct Part_1405E0E30
{
    int aData[9];                           // 0x00
};
struct Lambda_1405E0E30
{
    Part_1405E0E30 a;                       // 0x00
    Part_1405E0E30 b;                       // 0x24
    
};

struct Callable_1405E0E30
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405E0E30
{
    const void* pVtbl;                      // 0x00
    Lambda_1405E0E30 tLambda;               // 0x08

    __forceinline Holder_1405E0E30(Lambda_1405E0E30&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        std::launder(this)->pVtbl = g_0000000141650100;
    } 
};

struct Storage_1405E0E30
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405E0E30* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405E0E30(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1405E0E30&& tFrom)
    {
        Lambda_1405E0E30 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405E0E30*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405E0E30*)new (pAllocator->Allocate(sizeof(Holder_1405E0E30), 8)) Holder_1405E0E30(std::move(t));
    }
};

struct Job_1405E0E30
{
    void** pVtbl;                           // 0x00
    Storage_1405E0E30 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405E0E30(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_1405E0E30&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1405E0E30
{
    Job_1405E0E30* pShared;                 // 0x00

    JobPointer_1405E0E30(Job_1405E0E30* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_1405E0E30()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_1405E0E30&& tLambda, int nPriority)
{
    JobPointer_1405E0E30 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405E0E30), 8)) Job_1405E0E30(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
}

struct Unk141527CE0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    bool bSet;                              // 0x10
};
extern Unk141527CE0 g_0000000141EACBE0;   // 0x0000000141EACBE0
extern void* g_0000000141650118[];   // 0x0000000141650118
void sub_0000000141527CE0();   // 0x0000000141527CE0
extern "C" int __cdecl atexit(void (__cdecl* pFunction)());
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Initializer_1405E0E30
{
    __forceinline Initializer_1405E0E30()
    {
        memset(&g_0000000141EACBE0, 0, sizeof(g_0000000141EACBE0));
        g_0000000141EACBE0.bSet = true;
        g_0000000141EACBE0.pVtbl = g_0000000141650118;
        atexit(sub_0000000141527CE0);
    }
};

// 0x00000001405E0E30
void sub_00000001405E0E30(const Part_1405E0E30* pA, const Part_1405E0E30* pB)
{
    static Initializer_1405E0E30 s_tInit;
    Pools* const pPools = sub_0000000140750C80();
    Submit(pPools, Lambda_1405E0E30{ *pA, *pB }, 0);
}
