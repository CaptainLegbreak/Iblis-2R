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
extern char g_0000000141758ED0[];   // 0x0000000141758ED0

struct RefCount_140846DD0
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

struct Shared_140846DD0
{
    void* p;                                // 0x00
    RefCount_140846DD0* pRep;               // 0x08

    __forceinline Shared_140846DD0(const Shared_140846DD0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_140846DD0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Object_0000000140847080;
void sub_0000000140847080(Object_0000000140847080* pOwner);   // 0x0000000140847080
struct Copy_140591720
{
    alignas(8) char pad00[0x120];
    Copy_140591720(const Copy_140591720& src);   // 0x0000000140591720
    __forceinline ~Copy_140591720() { sub_0000000140847080(reinterpret_cast<Object_0000000140847080*>(this)); }
};
struct Shared_140846DD0;
struct Object_140591720;
struct Weak;
void sub_0000000140846B80(Object_140591720* pObject, Weak* pWeak);   // 0x0000000140846B80

struct Object_00000001408470F0;
void sub_00000001408470F0(Object_00000001408470F0* pOwner);   // 0x00000001408470F0

struct Object_1405ADE10
{
    Object_1405ADE10(const Object_1405ADE10& other);   // 0x00000001405ADE10
};

struct Captures_140846DD0
{
    Copy_140591720 tObject;                 // 0x000
    Shared_140846DD0 tShared;               // 0x120

    __forceinline Captures_140846DD0(const Copy_140591720& a, const Shared_140846DD0& b) : tObject(a), tShared(b) {}
    __forceinline ~Captures_140846DD0() {}
};
// The copy that goes into the job.
struct Lambda_140846DD0
{
    char aData[0x130];

    __forceinline Lambda_140846DD0(const Lambda_140846DD0& t) { new (this) Object_1405ADE10(reinterpret_cast<const Object_1405ADE10&>(t)); }
    __forceinline ~Lambda_140846DD0() { sub_00000001408470F0(reinterpret_cast<Object_00000001408470F0*>(this)); }
};

struct Callable_140846DD0
{
    virtual void Destroy(int nFlags);
};

struct Holder_140846DD0
{
    const void* pVtbl;                      // 0x00
    Lambda_140846DD0 tLambda;               // 0x08

    __forceinline Holder_140846DD0(Lambda_140846DD0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_0000000141758ED0;
    }
};

struct Storage_140846DD0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140846DD0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140846DD0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140846DD0&& tFrom)
    {
        Lambda_140846DD0 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140846DD0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140846DD0*)new (pAllocator->Allocate(sizeof(Holder_140846DD0), 8)) Holder_140846DD0(std::move(t));
    }
};

struct Job_140846DD0
{
    void** pVtbl;                           // 0x00
    Storage_140846DD0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140846DD0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_140846DD0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_140846DD0
{
    Job_140846DD0* pShared;                 // 0x00

    JobPointer_140846DD0(Job_140846DD0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_140846DD0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_140846DD0&& tLambda, int nPriority)
{
    JobPointer_140846DD0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140846DD0), 8)) Job_140846DD0(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
}

struct State_140846DD0
{
    int nBusy;                              // 0x00
    Copy_140591720 tObject;                 // 0x08
};

// 0x0000000140846DD0
void sub_0000000140846DD0(State_140846DD0* pThis, const Shared_140846DD0* pShared, int nEvent)
{
    if (nEvent == 3)
    {
        if (pThis->nBusy == 0)
            sub_0000000140846B80(reinterpret_cast<Object_140591720*>(&pThis->tObject), (Weak*)pShared);
        else
        {
            Pools* const pPools = sub_00000001407C14D0();
            Captures_140846DD0 t(pThis->tObject, *pShared);
            Submit(pPools, reinterpret_cast<Lambda_140846DD0&&>(t), 1);
        }
    }
}
