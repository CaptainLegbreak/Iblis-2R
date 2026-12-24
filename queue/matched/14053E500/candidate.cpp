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
extern const void* g_000000014164CDE0[];   // 0x000000014164CDE0

class RefCount_00000001407D5F40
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
struct SharedPtr_00000001404DCC80
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_00000001404DCC80(const SharedPtr_00000001404DCC80& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_00000001404DCC80(SharedPtr_00000001404DCC80&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    __forceinline ~SharedPtr_00000001404DCC80()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

void sub_000000014054FDE0(SharedPtr_00000001404DCC80 tTarget, const SharedPtr_00000001404DCC80& tArgument, int nValue);   // 0x000000014054FDE0

namespace
{
struct Lambda_140550060
{
    SharedPtr_00000001404DCC80 tFirst;         // 0x00
    const SharedPtr_00000001404DCC80 tSecond;  // 0x10  captured from a const reference, so it is copied, not moved
    int nValue;                                // 0x20

    Lambda_140550060(const SharedPtr_00000001404DCC80& a, const SharedPtr_00000001404DCC80& b, const int& n) : tFirst(a), tSecond(b), nValue(n) {}
    Lambda_140550060(Lambda_140550060&& t);
};

// Defined here with its verified body: LTCG saw which registers it leaves alone.
// 0x0000000140550060
__declspec(noinline) Lambda_140550060::Lambda_140550060(Lambda_140550060&& t) : tFirst(std::move(t.tFirst)), tSecond(t.tSecond), nValue(t.nValue) {}
}

// The lambda as a by-value argument, destroyed out of line.
struct Argument_14053E500 : Lambda_140550060
{
    __forceinline Argument_14053E500(Lambda_140550060&& t) : Lambda_140550060(std::move(t)) {}
    ~Argument_14053E500();   // 0x00000001404DCC80
};

struct Callable_14053E500
{
    virtual void Destroy(int nFlags);
};

struct Holder_14053E500
{
    const void* pVtbl;                      // 0x00
    Lambda_140550060 tLambda;               // 0x08

    __forceinline Holder_14053E500(Lambda_140550060&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014164CDE0;
    }
};

struct Storage_14053E500
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14053E500* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14053E500(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140550060&& tFrom)
    {
        Argument_14053E500 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14053E500*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14053E500*)new (pAllocator->Allocate(sizeof(Holder_14053E500), 8)) Holder_14053E500(std::move(t));
    }
};

struct Job_14053E500
{
    void** pVtbl;                           // 0x00
    Storage_14053E500 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14053E500(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_140550060&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct SharedPointer_000000014066B3B0
{
    Job_14053E500* pShared;                 // 0x00

    SharedPointer_000000014066B3B0(Job_14053E500* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_000000014066B3B0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_140550060&& tLambda)
{
    SharedPointer_000000014066B3B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14053E500), 8)) Job_14053E500(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 0);
}

struct Dispatcher_14053E500
{
    int nMode;                              // 0x00
    SharedPtr_00000001404DCC80 tTarget;     // 0x08
    int nValue;                             // 0x18
};

// 0x000000014053E500
void sub_000000014053E500(Dispatcher_14053E500* pThis, const SharedPtr_00000001404DCC80& tArgument)
{
    if (pThis->nMode == 0)
        sub_000000014054FDE0(pThis->tTarget, tArgument, pThis->nValue);
    else
    {
        Pools* pPools = sub_0000000140750C80();
        Submit(pPools, Lambda_140550060(pThis->tTarget, tArgument, pThis->nValue));
    }
}
