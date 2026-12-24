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
extern char g_000000014164C610[];   // 0x000000014164C610

struct RefCount_14051CAB0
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

struct Shared_14051CAB0
{
    void* p;                                // 0x00
    RefCount_14051CAB0* pRep;               // 0x08

    __forceinline Shared_14051CAB0(const Shared_14051CAB0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct Copy_14051CCB0
{
    alignas(8) char pad00[0x120];
    Copy_14051CCB0(const Copy_14051CCB0& src);   // 0x000000014051CCB0
};
struct Shared_14051CAB0;
struct Object_14051CCB0;
struct Weak;
void sub_000000014051C7F0(Object_14051CCB0* pObject, Weak* pWeak);   // 0x000000014051C7F0

struct Owner_140528D00;
void sub_0000000140528D00(Owner_140528D00* pOwner);   // 0x0000000140528D00

struct Object_14053E120
{
    Object_14053E120(const Object_14053E120& other);   // 0x000000014053E120
};

struct Captures_14051CAB0
{
    Copy_14051CCB0 tObject;                 // 0x000
    Shared_14051CAB0 tShared;               // 0x120

    __forceinline Captures_14051CAB0(const Copy_14051CCB0& a, const Shared_14051CAB0& b) : tObject(a), tShared(b) {}
    __forceinline ~Captures_14051CAB0() { sub_0000000140528D00(reinterpret_cast<Owner_140528D00*>(this)); }
};
// The copy that goes into the job.
struct Lambda_14051CAB0
{
    char aData[0x130];

    __forceinline Lambda_14051CAB0(const Lambda_14051CAB0& t) { new (this) Object_14053E120(reinterpret_cast<const Object_14053E120&>(t)); }
    __forceinline ~Lambda_14051CAB0() { sub_0000000140528D00(reinterpret_cast<Owner_140528D00*>(this)); }
};

struct Callable_14051CAB0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14051CAB0
{
    const void* pVtbl;                      // 0x00
    Lambda_14051CAB0 tLambda;               // 0x08

    __forceinline Holder_14051CAB0(Lambda_14051CAB0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014164C610;
    }
};

struct Storage_14051CAB0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14051CAB0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14051CAB0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14051CAB0&& tFrom)
    {
        Lambda_14051CAB0 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14051CAB0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14051CAB0*)new (pAllocator->Allocate(sizeof(Holder_14051CAB0), 8)) Holder_14051CAB0(std::move(t));
    }
};

struct Job_14051CAB0
{
    void** pVtbl;                           // 0x00
    Storage_14051CAB0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14051CAB0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_14051CAB0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_14051CAB0
{
    Job_14051CAB0* pShared;                 // 0x00

    JobPointer_14051CAB0(Job_14051CAB0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_14051CAB0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_14051CAB0&& tLambda, int nPriority)
{
    JobPointer_14051CAB0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14051CAB0), 8)) Job_14051CAB0(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
}

struct State_14051CAB0
{
    int nBusy;                              // 0x00
    Copy_14051CCB0 tObject;                 // 0x08
};

// 0x000000014051CAB0
void sub_000000014051CAB0(State_14051CAB0* pThis, const Shared_14051CAB0* pShared, int nEvent)
{
    if (nEvent == 3)
    {
        if (pThis->nBusy == 0)
            sub_000000014051C7F0(reinterpret_cast<Object_14051CCB0*>(&pThis->tObject), (Weak*)pShared);
        else
        {
            Pools* const pPools = sub_0000000140750C80();
            Captures_14051CAB0 t(pThis->tObject, *pShared);
            Submit(pPools, reinterpret_cast<Lambda_14051CAB0&&>(t), 1);
        }
    }
}
