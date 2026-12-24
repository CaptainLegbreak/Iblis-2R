// iblis: std:c++17
// With bPost set, queues a job at priority 2 that calls back into this object; otherwise forwards to the
// object at +8 with flag 0x10.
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
extern const void* g_00000001416703F8[];   // 0x00000001416703F8

struct Callable_1408BC7C0
{
    virtual void Destroy(int nFlags);
};

// The posted work: a lambda that captures the owner.
struct Lambda_1408BC7C0
{
    void* pOwner;                           // 0x00
};
struct Holder_1408BC7C0
{
    const void** pVtbl;                           // 0x00
    Lambda_1408BC7C0 tLambda;               // 0x08

    Holder_1408BC7C0(const Lambda_1408BC7C0& t) : tLambda(t)
    {
        pVtbl = g_00000001416703F8;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_1408BC7C0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408BC7C0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408BC7C0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1408BC7C0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408BC7C0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_1408BC7C0*)new (aInline) Holder_1408BC7C0(t);
    }
};

struct Job_1408BC7C0
{
    void** pVtbl;                           // 0x00
    Storage_1408BC7C0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1408BC7C0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    void Set(const Lambda_1408BC7C0& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_1408BC7C0
{
    Job_1408BC7C0* pShared;                 // 0x00
    SharedPointer_1408BC7C0(Job_1408BC7C0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_1408BC7C0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};
void sub_0000000140E79090(void* pTarget, int nFlags);   // 0x0000000140E79090
struct Owner_1408BC7C0
{
    char pad00[8];
    void* pTarget;                          // 0x08
};

// 0x00000001408BC7C0
void sub_00000001408BC7C0(Owner_1408BC7C0* pThis, bool bPost)
{
    if (bPost)
    {
        Lambda_1408BC7C0 tLambda = { pThis };
        Pools* pPools = sub_0000000140750C80();
        SharedPointer_1408BC7C0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1408BC7C0), 8)) Job_1408BC7C0(&pPools->tAllocator));
        tJob.pShared->Set(tLambda);
        sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 2);
    }
    else
        sub_0000000140E79090(pThis->pTarget, 0x10);
}
