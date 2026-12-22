// iblis: std:c++17
// Returns the owner's current shared state; unless it is already finished or another call is waiting on it, first
// queues a job holding a reference to it.
#include <new>
#include <utility>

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
extern const void* g_00000001417589B8[];   // 0x00000001417589B8

struct Counted_140834960
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
    unsigned char nState;                   // 0xC8
};
void sub_000000014091E930(Counted_140834960* pObject);   // 0x000000014091E930

struct Ref_140834960
{
    Counted_140834960* pObject;             // 0x00

    Ref_140834960() : pObject(nullptr) {}
    Ref_140834960(const Ref_140834960& o) : pObject(o.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
    Ref_140834960(Ref_140834960&& o) : pObject(o.pObject)
    {
        o.pObject = nullptr;
    }
    ~Ref_140834960()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

struct Lambda_140834960
{
    Ref_140834960 tRef;                     // 0x00
};

struct Callable_140834960
{
    virtual void Destroy(int nFlags);
};

struct Holder_140834960
{
    const void** pVtbl;                     // 0x00
    Lambda_140834960 tLambda;               // 0x08

    Holder_140834960(Lambda_140834960&& t) : tLambda(std::move(t))
    {
        pVtbl = g_00000001417589B8;
    }
};

struct Storage_140834960
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140834960* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140834960(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(Lambda_140834960&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140834960*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_140834960*)new (aInline) Holder_140834960(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Job_140834960
{
    void** pVtbl;                           // 0x00
    Storage_140834960 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140834960(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(Lambda_140834960&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedPointer_00000001406DAFE0
{
    Job_140834960* pShared;                 // 0x00

    SharedPointer_00000001406DAFE0(Job_140834960* p) : pShared(p)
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

__forceinline void Submit(Pools* pPools, Lambda_140834960 tLambda)
{
    SharedPointer_00000001406DAFE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140834960), 8)) Job_140834960(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
}

__forceinline void Post(const Ref_140834960& tRef)
{
    Lambda_140834960 tLambda{tRef};
    Pools* pPools = sub_00000001407C14D0();
    Submit(pPools, tLambda);
}

struct Result_140834960
{
    Ref_140834960 tRef;                     // 0x00
    bool bWaiting;                          // 0x08
};

struct Owner_140834960
{
    Result_140834960 sub_0000000140837F50();   // 0x0000000140837F50
    Ref_140834960 sub_0000000140834960();
};

// 0x0000000140834960
Ref_140834960 Owner_140834960::sub_0000000140834960()
{
    Result_140834960 tResult = sub_0000000140837F50();
    if (!tResult.tRef.pObject)
        return Ref_140834960();
    if (tResult.tRef.pObject->nState != 4 && !tResult.bWaiting)
        Post(tResult.tRef);
    return tResult.tRef;
}
