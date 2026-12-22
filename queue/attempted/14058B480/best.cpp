// On result 3, copies the caller's request with a use of its owner into a job and queues it at priority 1; without a
// worker context it runs the request in place.
#include <new>

extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedCompareExchange, __iso_volatile_load32, _InterlockedExchangeAdd16)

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
extern const void* g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_00000001417391E8[];   // 0x00000001417391E8

struct RefCount_1405ACA50
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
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

struct Object_14058B680
{
    void* aData[0x24];

    Object_14058B680() {}
};
Object_14058B680* sub_000000014058B680(Object_14058B680* pTo, const Object_14058B680* pFrom);   // 0x000000014058B680
void sub_000000014058B200(Object_14058B680* pRequest);   // 0x000000014058B200

struct Weak_14058B480
{
    void* pObject;                          // 0x00
    RefCount_1405ACA50* pRefCount;          // 0x08

    __forceinline Weak_14058B480(const Weak_14058B480& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Payload_1405ACA50 { void* aData[2]; };
struct Owner_140597630;
void sub_0000000140597630(Owner_140597630* pOwner);   // 0x0000000140597630

// The queued callable's captures: the request, then the use of its owner.
struct Object_1405ACA50
{
    Payload_1405ACA50 tBase;                // 0x000
    unsigned char pad010[0x110];
    void* pObject;                          // 0x120
    RefCount_1405ACA50* pRefCount;          // 0x128

    Object_1405ACA50(const Object_1405ACA50& other);   // 0x00000001405ACA50
    __forceinline Object_1405ACA50(const Object_14058B680* pRequest, const Weak_14058B480& tOwner)
    {
        sub_000000014058B680((Object_14058B680*)this, pRequest);
        new (&pObject) Weak_14058B480(tOwner);
    }
    __forceinline ~Object_1405ACA50() { sub_0000000140597630((Owner_140597630*)this); }
};

struct Callable_14058B480
{
    virtual void Destroy(int nFlags);
};

struct HolderBase_14058B480
{
    const void** pVtbl;                     // 0x00

    HolderBase_14058B480() { pVtbl = g_0000000141717B20; }
};
struct Holder_14058B480 : HolderBase_14058B480, Object_1405ACA50
{
    __forceinline Holder_14058B480(const Object_1405ACA50& t) : Object_1405ACA50(t) { pVtbl = g_00000001417391E8; }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_14058B480
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14058B480* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14058B480(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(const Object_1405ACA50& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14058B480*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14058B480*)new (pAllocator->Allocate(sizeof(Holder_14058B480), 8)) Holder_14058B480(t);
    }
};

struct Job_14058B480
{
    void** pVtbl;                           // 0x00
    Storage_14058B480 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    __forceinline Job_14058B480(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(const Object_1405ACA50& t)
    {
        n2B = 1;
        Object_1405ACA50 tCopy(t);
        tCallable.Set(tCopy);
    }
};

struct JobPointer_14058B480
{
    Job_14058B480* pShared;                 // 0x00

    __forceinline JobPointer_14058B480(Job_14058B480* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    __forceinline ~JobPointer_14058B480()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

struct Request_14058B480
{
    int nMode;                              // 0x00
    Object_14058B680 tRequest;              // 0x08

    void Run(const Weak_14058B480* pOwner, int nResult);
};

__forceinline void QueueJob(Pools* pPools, const Object_1405ACA50& t)
{
    JobPointer_14058B480 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14058B480), 8)) Job_14058B480(&pPools->tAllocator));
    tJob.pShared->Set(t);
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 1);
}

// 0x000000014058B480
void Request_14058B480::Run(const Weak_14058B480* pOwner, int nResult)
{
    if (nResult != 3)
        return;
    if (nMode == 0)
    {
        sub_000000014058B200(&tRequest);
        return;
    }
    Pools* pPools = sub_00000001407C14D0();
    QueueJob(pPools, Object_1405ACA50(&tRequest, *pOwner));
}
