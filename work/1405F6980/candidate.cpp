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

struct Queue_1407C1130;
struct Lambda_1405F6980;
struct SharedPointer_00000001406DAFE0;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    SharedPointer_00000001406DAFE0 sub_00000001405F7800(Lambda_1405F6980&& tLambda);   // 0x00000001405F7800
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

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

void sub_00000001405F75D0(SharedPtr_000000014054B4E0 tTarget, const SharedPtr_000000014054B4E0& tArgument);   // 0x00000001405F75D0

struct Lambda_1405F6980
{
    SharedPtr_000000014054B4E0 tFirst;         // 0x00
    const SharedPtr_000000014054B4E0 tSecond;  // 0x10  captured from a const reference

    Lambda_1405F6980(const SharedPtr_000000014054B4E0& a, const SharedPtr_000000014054B4E0& b) : tFirst(a), tSecond(b) {}
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short nRefs;                            // 0x28
};
struct SharedPointer_00000001406DAFE0
{
    SharedObject* pShared;                  // 0x00

    ~SharedPointer_00000001406DAFE0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            SharedObject* pOld = pShared;
            pOld->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pOld);
        }
    }
};

struct Dispatcher_1405F6980
{
    int nMode;                              // 0x00
    SharedPtr_000000014054B4E0 tTarget;     // 0x08
};

// 0x00000001405F6980
void sub_00000001405F6980(Dispatcher_1405F6980* pThis, const SharedPtr_000000014054B4E0& tArgument)
{
    if (pThis->nMode == 0)
    {
        struct T { int a,b,c; } t; void* volatile* q = nullptr; if (q) *q = &t;
        sub_00000001405F75D0(pThis->tTarget, tArgument);
    }
    else
        sub_00000001407C14D0()->sub_00000001405F7800(Lambda_1405F6980(pThis->tTarget, tArgument));
}
