// iblis: std:c++17
// In state 5, queues a job at priority 1 whose lambda captures nothing.
#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd)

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
extern const void* g_000000014164FF90[];   // 0x000000014164FF90

struct Callable_1405DC5B0
{
    virtual void Destroy(int nFlags);
};

// The posted work: a lambda without captures.
struct Lambda_1405DC5B0
{
    char nEmpty;                            // the byte of an empty object, copied along
};
struct Holder_1405DC5B0
{
    const void** pVtbl;                           // 0x00
    Lambda_1405DC5B0 tLambda;               // 0x08

    Holder_1405DC5B0(const Lambda_1405DC5B0& t) : tLambda(t)
    {
        pVtbl = g_000000014164FF90;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_1405DC5B0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405DC5B0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405DC5B0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1405DC5B0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405DC5B0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_1405DC5B0*)new (aInline) Holder_1405DC5B0(t);
    }
};

struct Job_1405DC5B0
{
    void** pVtbl;                           // 0x00
    Storage_1405DC5B0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405DC5B0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    void Set(const Lambda_1405DC5B0& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_1405DC5B0
{
    Job_1405DC5B0* pShared;                 // 0x00
    SharedPointer_1405DC5B0(Job_1405DC5B0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_1405DC5B0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};
extern int g_0000000141E073D8;   // 0x0000000141E073D8

// 0x00000001405DC5B0
void sub_00000001405DC5B0()
{
    if (g_0000000141E073D8 != 5)
        return;
    Lambda_1405DC5B0 tLambda;
    Pools* pPools = sub_0000000140750C80();
    SharedPointer_1405DC5B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405DC5B0), 8)) Job_1405DC5B0(&pPools->tAllocator));
    tJob.pShared->Set(tLambda);
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 1);
}
