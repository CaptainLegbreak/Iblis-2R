// iblis: std:c++17
// Runs the task at once when the dispatcher is in immediate mode, otherwise queues it as a job (a lambda holding the
// dispatcher's target, the argument and the priority) on the scheduler.
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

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
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_000000014173B148[];   // 0x000000014173B148

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference; a copy is taken only while the object is still alive.
struct SharedPtr_000000014054B4E0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_000000014054B4E0(const SharedPtr_000000014054B4E0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_000000014054B4E0(SharedPtr_000000014054B4E0&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~SharedPtr_000000014054B4E0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

void sub_00000001405F7010(SharedPtr_000000014054B4E0 tTarget, const SharedPtr_000000014054B4E0& tArgument, int nValue);   // 0x00000001405F7010

namespace
{
struct Lambda_1405BEB00
{
    SharedPtr_000000014054B4E0 tFirst;         // 0x00
    const SharedPtr_000000014054B4E0 tSecond;  // 0x10  captured from a const reference, so it is copied, not moved
    int nValue;                                // 0x20

    Lambda_1405BEB00(const SharedPtr_000000014054B4E0& a, const SharedPtr_000000014054B4E0& b, const int& n) : tFirst(a), tSecond(b), nValue(n) {}
    Lambda_1405BEB00(Lambda_1405BEB00&& t);
};

// Defined here with its verified body: LTCG saw which registers it leaves alone.
// 0x00000001405BEB00
__declspec(noinline) Lambda_1405BEB00::Lambda_1405BEB00(Lambda_1405BEB00&& t) : tFirst(std::move(t.tFirst)), tSecond(t.tSecond), nValue(t.nValue) {}
}

// The lambda as a by-value argument, destroyed out of line.
struct Argument_1405F6420 : Lambda_1405BEB00
{
    __forceinline Argument_1405F6420(Lambda_1405BEB00&& t) : Lambda_1405BEB00(std::move(t)) {}
    ~Argument_1405F6420();   // 0x000000014054B4E0
};

struct Callable_1405F6420
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405F6420
{
    const void* pVtbl;                      // 0x00
    Lambda_1405BEB00 tLambda;               // 0x08

    __forceinline Holder_1405F6420(Lambda_1405BEB00&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014173B148;
    }
};

struct Storage_1405F6420
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405F6420* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405F6420(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1405BEB00&& tFrom)
    {
        Argument_1405F6420 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405F6420*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405F6420*)new (pAllocator->Allocate(sizeof(Holder_1405F6420), 8)) Holder_1405F6420(std::move(t));
    }
};

struct Job_1405F6420
{
    void** pVtbl;                           // 0x00
    Storage_1405F6420 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405F6420(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_1405BEB00&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct SharedPointer_00000001406DAFE0
{
    Job_1405F6420* pShared;                 // 0x00

    SharedPointer_00000001406DAFE0(Job_1405F6420* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_00000001406DAFE0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_1405BEB00&& tLambda)
{
    SharedPointer_00000001406DAFE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1405F6420), 8)) Job_1405F6420(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
}

struct Dispatcher_1405F6420
{
    int nMode;                              // 0x00
    SharedPtr_000000014054B4E0 tTarget;     // 0x08
    int nValue;                             // 0x18
};

// 0x00000001405F6420
void sub_00000001405F6420(Dispatcher_1405F6420* pThis, const SharedPtr_000000014054B4E0& tArgument)
{
    if (pThis->nMode == 0)
        sub_00000001405F7010(pThis->tTarget, tArgument, pThis->nValue);
    else
    {
        Pools* pPools = sub_00000001407C14D0();
        Submit(pPools, Lambda_1405BEB00(pThis->tTarget, tArgument, pThis->nValue));
    }
}
