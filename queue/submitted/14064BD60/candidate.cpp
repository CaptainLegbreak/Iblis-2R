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

struct Queue_1407C1130;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* g_000000014173CC00[];   // 0x000000014173CC00

struct Callable_14064BD60
{
    virtual void Destroy(int nFlags);
};

// The posted work: a lambda without captures.
struct Lambda_14064BD60
{
    char nEmpty;                            // the byte of an empty object, copied along
};
struct Holder_14064BD60
{
    const void** pVtbl;                           // 0x00
    Lambda_14064BD60 tLambda;               // 0x08

    Holder_14064BD60(const Lambda_14064BD60& t) : tLambda(t)
    {
        pVtbl = g_000000014173CC00;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_14064BD60
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14064BD60* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14064BD60(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_14064BD60& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14064BD60*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_14064BD60*)new (aInline) Holder_14064BD60(t);
    }
};

struct Job_14064BD60
{
    void** pVtbl;                           // 0x00
    Storage_14064BD60 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14064BD60(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(const Lambda_14064BD60& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_14064BD60
{
    Job_14064BD60* pShared;                 // 0x00
    SharedPointer_14064BD60(Job_14064BD60* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_14064BD60()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};
extern int g_0000000141EF6698;   // 0x0000000141EF6698

// 0x000000014064BD60
void sub_000000014064BD60()
{
    if (g_0000000141EF6698 != 5)
        return;
    Lambda_14064BD60 tLambda;
    Pools* pPools = sub_00000001407C14D0();
    SharedPointer_14064BD60 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14064BD60), 8)) Job_14064BD60(&pPools->tAllocator));
    tJob.pShared->Set(tLambda);
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 1);
}
