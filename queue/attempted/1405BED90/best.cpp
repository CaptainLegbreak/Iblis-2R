// iblis: std:c++17
// Makes a job on the scheduler's pool, stores the callable in it (a lambda holding a shared reference it moves and one
// it takes only while the object is still alive), drops the moved-from lambda and queues the job at priority 0.
#include <new>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedCompareExchange)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_1407C1130;
struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_00000001417395B0[];   // 0x00000001417395B0

struct RefCount_0000000140847080
{
    void** pVtbl;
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

// A shared reference that is moved.
struct Moved_1405BED90
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    template<typename T> static T* Take(T*& p) { T* pOld = p; p = nullptr; return pOld; }
    Moved_1405BED90(Moved_1405BED90&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pObject = nullptr; t.pRefCount = nullptr; }
};
// A shared reference taken again on copy only while the object is still alive.
struct Locked_1405BED90
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Locked_1405BED90(const Locked_1405BED90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Lambda_1405BED90
{
    Moved_1405BED90 tFirst;                 // 0x00
    Locked_1405BED90 tSecond;               // 0x10

    Lambda_1405BED90(Lambda_1405BED90&& t) : tFirst(static_cast<Moved_1405BED90&&>(t.tFirst)), tSecond(t.tSecond) {}
    __declspec(noalias) ~Lambda_1405BED90();   // 0x000000014054B4E0
};

struct Callable_1405BED90
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405BED90
{
    const void** pVtbl;                     // 0x00
    Lambda_1405BED90 tLambda;               // 0x08

    Holder_1405BED90(Lambda_1405BED90&& t) : pVtbl(g_0000000141717B20), tLambda(static_cast<Lambda_1405BED90&&>(t))
    {
        pVtbl = g_00000001417395B0;
    }
};

struct Storage_1405BED90
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405BED90* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405BED90(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void operator=(Lambda_1405BED90 t)
    {
        
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405BED90*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405BED90*)new (pAllocator->Allocate(sizeof(Holder_1405BED90), 8)) Holder_1405BED90(static_cast<Lambda_1405BED90&&>(t));
    
    }
};

struct Job_1405BED90
{
    void** pVtbl;                           // 0x00
    Storage_1405BED90 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405BED90(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(Lambda_1405BED90&& t)
    {
        n2B = 1;
        tCallable = (static_cast<Lambda_1405BED90&&>(t));
    }
};

struct SharedPointer_1405BED90
{
    Job_1405BED90* pShared;                 // 0x00

    SharedPointer_1405BED90(Job_1405BED90* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    SharedPointer_1405BED90(const SharedPointer_1405BED90& t);
    ~SharedPointer_1405BED90();
    Job_1405BED90& Get() const { return *pShared; }
    Job_1405BED90* operator->() const { return pShared; }
};

struct Scheduler_1405BED90 : Pools
{
    SharedPointer_1405BED90 Submit(Lambda_1405BED90&& tLambda);
};

// 0x00000001405BED90
SharedPointer_1405BED90 Scheduler_1405BED90::Submit(Lambda_1405BED90&& tLambda)
{
    SharedPointer_1405BED90 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1405BED90), 8)) Job_1405BED90(&tAllocator));
    tJob.pShared->n2B = 1;
    tJob.pShared->tCallable = static_cast<Lambda_1405BED90&&>(tLambda);
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 0);
    return tJob;
}
