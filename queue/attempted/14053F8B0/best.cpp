// iblis: std:c++17
// Runs the task at once when the dispatcher is in immediate mode, otherwise queues it as a job (a lambda holding the
// dispatcher's target and the argument) on the scheduler.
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
struct Lambda_14053F8B0;
struct SharedPointer_000000014066B3B0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    SharedPointer_000000014066B3B0 sub_0000000140550320(Lambda_14053F8B0&& tLambda);   // 0x0000000140550320
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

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

void sub_00000001405500C0(SharedPtr_00000001404DCC80 tTarget, const SharedPtr_00000001404DCC80& tArgument);   // 0x00000001405500C0

struct Lambda_14053F8B0
{
    SharedPtr_00000001404DCC80 tFirst;         // 0x00
    const SharedPtr_00000001404DCC80 tSecond;  // 0x10  captured from a const reference

    Lambda_14053F8B0(const SharedPtr_00000001404DCC80& a, const SharedPtr_00000001404DCC80& b) : tFirst(a), tSecond(b) {}
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short nRefs;                            // 0x28
};
struct SharedPointer_000000014066B3B0
{
    SharedObject* pShared;                  // 0x00

    ~SharedPointer_000000014066B3B0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            SharedObject* pOld = pShared;
            pOld->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pOld);
        }
    }
};

struct Dispatcher_14053F8B0
{
    int nMode;                              // 0x00
    SharedPtr_00000001404DCC80 tTarget;     // 0x08
};

// 0x000000014053F8B0
void sub_000000014053F8B0(Dispatcher_14053F8B0* pThis, const SharedPtr_00000001404DCC80& tArgument)
{
    if (pThis->nMode == 0)
    {
        struct T { int a,b,c; } t; void* volatile* q = nullptr; if (q) *q = &t;
        sub_00000001405500C0(pThis->tTarget, tArgument);
    }
    else
        sub_0000000140750C80()->sub_0000000140550320(Lambda_14053F8B0(pThis->tTarget, tArgument));
}
