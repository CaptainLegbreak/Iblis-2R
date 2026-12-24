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
extern char g_000000014166BD08[];   // 0x000000014166BD08

struct RefCount_1407D5C90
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

struct Shared_1407D5C90
{
    void* p;                                // 0x00
    RefCount_1407D5C90* pRep;               // 0x08

    __forceinline Shared_1407D5C90(const Shared_1407D5C90& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    __forceinline ~Shared_1407D5C90()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Object_00000001407D5F40;
void sub_00000001407D5F40(Object_00000001407D5F40* pOwner);   // 0x00000001407D5F40
struct Copy_140522D90
{
    alignas(8) char pad00[0x120];
    Copy_140522D90(const Copy_140522D90& src);   // 0x0000000140522D90
    __forceinline ~Copy_140522D90() { sub_00000001407D5F40(reinterpret_cast<Object_00000001407D5F40*>(this)); }
};
struct Shared_1407D5C90;
struct Object_140522D90;
struct Weak;
void sub_00000001407D5A10(Object_140522D90* pObject, Weak* pWeak);   // 0x00000001407D5A10

struct Object_00000001407D5FB0;
void sub_00000001407D5FB0(Object_00000001407D5FB0* pOwner);   // 0x00000001407D5FB0

struct Object_14053F4E0
{
    Object_14053F4E0(const Object_14053F4E0& other);   // 0x000000014053F4E0
};

struct Captures_1407D5C90
{
    Copy_140522D90 tObject;                 // 0x000
    Shared_1407D5C90 tShared;               // 0x120

    __forceinline Captures_1407D5C90(const Copy_140522D90& a, const Shared_1407D5C90& b) : tObject(a), tShared(b) {}
    __forceinline ~Captures_1407D5C90() {}
};
// The copy that goes into the job.
struct Lambda_1407D5C90
{
    char aData[0x130];

    __forceinline Lambda_1407D5C90(const Lambda_1407D5C90& t) { new (this) Object_14053F4E0(reinterpret_cast<const Object_14053F4E0&>(t)); }
    __forceinline ~Lambda_1407D5C90() { sub_00000001407D5FB0(reinterpret_cast<Object_00000001407D5FB0*>(this)); }
};

struct Callable_1407D5C90
{
    virtual void Destroy(int nFlags);
};

struct Holder_1407D5C90
{
    const void* pVtbl;                      // 0x00
    Lambda_1407D5C90 tLambda;               // 0x08

    __forceinline Holder_1407D5C90(Lambda_1407D5C90&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014166BD08;
    }
};

struct Storage_1407D5C90
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407D5C90* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407D5C90(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1407D5C90&& tFrom)
    {
        Lambda_1407D5C90 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407D5C90*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407D5C90*)new (pAllocator->Allocate(sizeof(Holder_1407D5C90), 8)) Holder_1407D5C90(std::move(t));
    }
};

struct Job_1407D5C90
{
    void** pVtbl;                           // 0x00
    Storage_1407D5C90 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407D5C90(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_1407D5C90&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1407D5C90
{
    Job_1407D5C90* pShared;                 // 0x00

    JobPointer_1407D5C90(Job_1407D5C90* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_1407D5C90()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_1407D5C90&& tLambda, int nPriority)
{
    JobPointer_1407D5C90 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1407D5C90), 8)) Job_1407D5C90(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
}

struct State_1407D5C90
{
    int nBusy;                              // 0x00
    Copy_140522D90 tObject;                 // 0x08
};

// 0x00000001407D5C90
void sub_00000001407D5C90(State_1407D5C90* pThis, const Shared_1407D5C90* pShared, int nEvent)
{
    if (nEvent == 3)
    {
        if (pThis->nBusy == 0)
            sub_00000001407D5A10(reinterpret_cast<Object_140522D90*>(&pThis->tObject), (Weak*)pShared);
        else
        {
            Pools* const pPools = sub_0000000140750C80();
            Captures_1407D5C90 t(pThis->tObject, *pShared);
            Submit(pPools, reinterpret_cast<Lambda_1407D5C90&&>(t), 1);
        }
    }
}
