// iblis: std:c++17
// Queues a job that runs a callable made from the arguments.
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
extern char g_00000001417391E8[];   // 0x00000001417391E8

struct RefCount_14058B480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_14058B480
{
    void* p;                                // 0x00
    RefCount_14058B480* pRep;               // 0x08

    __forceinline Shared_14058B480(const Shared_14058B480& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Copy_14058B680
{
    alignas(8) char pad00[0x120];
    Copy_14058B680(const Copy_14058B680& src);   // 0x000000014058B680
};
struct Shared_14058B480;
struct Object_14058B680;
struct Weak;
void sub_000000014058B200(Object_14058B680* pObject, Weak* pWeak);   // 0x000000014058B200

struct Owner_140597630;
void sub_0000000140597630(Owner_140597630* pOwner);   // 0x0000000140597630

struct Object_1405ACA50
{
    Object_1405ACA50(const Object_1405ACA50& other);   // 0x00000001405ACA50
};

struct Captures_14058B480
{
    Copy_14058B680 tObject;                 // 0x000
    Shared_14058B480 tShared;               // 0x120

    __forceinline Captures_14058B480(const Copy_14058B680& a, const Shared_14058B480& b) : tObject(a), tShared(b) {}
    __forceinline ~Captures_14058B480() { sub_0000000140597630(reinterpret_cast<Owner_140597630*>(this)); }
};
// The copy that goes into the job.
struct Lambda_14058B480
{
    char aData[0x130];

    __forceinline Lambda_14058B480(const Lambda_14058B480& t) { new (this) Object_1405ACA50(reinterpret_cast<const Object_1405ACA50&>(t)); }
    __forceinline ~Lambda_14058B480() { sub_0000000140597630(reinterpret_cast<Owner_140597630*>(this)); }
};

struct Callable_14058B480
{
    virtual void Destroy(int nFlags);
};

struct Holder_14058B480
{
    const void* pVtbl;                      // 0x00
    Lambda_14058B480 tLambda;               // 0x08

    __forceinline Holder_14058B480(Lambda_14058B480&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_00000001417391E8;
    }
};

struct Storage_14058B480
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14058B480* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14058B480(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14058B480&& tFrom)
    {
        Lambda_14058B480 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14058B480*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14058B480*)new (pAllocator->Allocate(sizeof(Holder_14058B480), 8)) Holder_14058B480(std::move(t));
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

    Job_14058B480(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_14058B480&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_14058B480
{
    Job_14058B480* pShared;                 // 0x00

    JobPointer_14058B480(Job_14058B480* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_14058B480()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_14058B480&& tLambda, int nPriority)
{
    JobPointer_14058B480 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14058B480), 8)) Job_14058B480(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
}

struct State_14058B480
{
    int nBusy;                              // 0x00
    Copy_14058B680 tObject;                 // 0x08
};

// 0x000000014058B480
void sub_000000014058B480(State_14058B480* pThis, const Shared_14058B480* pShared, int nEvent)
{
    if (nEvent == 3)
    {
        if (pThis->nBusy == 0)
            sub_000000014058B200(reinterpret_cast<Object_14058B680*>(&pThis->tObject), (Weak*)pShared);
        else
        {
            Pools* const pPools = sub_00000001407C14D0();
            Captures_14058B480 t(pThis->tObject, *pShared);
            Submit(pPools, reinterpret_cast<Lambda_14058B480&&>(t), 1);
        }
    }
}
