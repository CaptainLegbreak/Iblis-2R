// iblis: std:c++17
// Finds or makes the resource of a file; a new one that isn't loaded yet gets a job that loads it.
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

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
extern const char g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_000000014175E2E0[];   // 0x000000014175E2E0

struct Resource_14094FC80
{
    char pad000[0xC4];
    long volatile nRefs;                    // 0xC4
    unsigned char nState;                   // 0xC8, 4: loaded

    // An acquire load of the engine's own kind: a plain read between two compiler barriers.
    unsigned char State() const
    {
        _ReadWriteBarrier();
        const unsigned char n = nState;
        _ReadWriteBarrier();
        return n;
    }
};
void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted reference to a resource.
struct ResourceRef_14094FC80
{
    Resource_14094FC80* p;                  // 0x00

    ResourceRef_14094FC80(std::nullptr_t) : p(nullptr) {}
    ResourceRef_14094FC80(const ResourceRef_14094FC80& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ResourceRef_14094FC80(ResourceRef_14094FC80&& t) : p(t.p) { t.p = nullptr; }
    __forceinline ~ResourceRef_14094FC80()
    {
        if (p)
            sub_00000001408F7D90(p);
    }
};

struct Lookup_14094FC80
{
    ResourceRef_14094FC80 tResource;        // 0x00
    bool bFound;                            // 0x08
};

class Manager_14094FC80
{
public:
    ResourceRef_14094FC80 Open(const char* szPath);
    // noalias: the image keeps the returned pointer in a register across the later calls, so its slot had not escaped here.
    __declspec(noalias) Lookup_14094FC80 sub_0000000140950090(const char* szPath);   // 0x0000000140950090
};

struct Lambda_14094FC80
{
    ResourceRef_14094FC80 tResource;

    Lambda_14094FC80(const ResourceRef_14094FC80& t) : tResource(t) {}
    Lambda_14094FC80(const Lambda_14094FC80& t) : tResource(t.tResource) {}
    Lambda_14094FC80(Lambda_14094FC80&& t) : tResource(std::move(t.tResource)) {}
};

struct Callable_14094FC80
{
    virtual void Destroy(int nFlags);
};

struct Holder_14094FC80
{
    const void* pVtbl;                      // 0x00
    Lambda_14094FC80 tLambda;               // 0x08

    __forceinline Holder_14094FC80(Lambda_14094FC80&& t) : pVtbl(g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014175E2E0;
    }
};

struct Storage_14094FC80
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14094FC80* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14094FC80(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14094FC80&& tFrom)
    {
        Lambda_14094FC80 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14094FC80*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14094FC80*)new (aInline) Holder_14094FC80(std::move(t));
    }
};

struct Job_14094FC80
{
    void** pVtbl;                           // 0x00
    Storage_14094FC80 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14094FC80(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_14094FC80&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_14094FC80
{
    Job_14094FC80* pShared;                 // 0x00

    JobPointer_14094FC80(Job_14094FC80* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_14094FC80()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, const Lambda_14094FC80& tFrom)
{
    Lambda_14094FC80 tLambda(tFrom);
    JobPointer_14094FC80 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14094FC80), 8)) Job_14094FC80(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
}

// 0x000000014094FC80
ResourceRef_14094FC80 Manager_14094FC80::Open(const char* szPath)
{
    Lookup_14094FC80 tFound = sub_0000000140950090(szPath);
    if (!tFound.tResource.p)
        return nullptr;
    if (tFound.tResource.p->State() != 4 && !tFound.bFound)
        Submit(sub_00000001407C14D0(), Lambda_14094FC80(tFound.tResource));
    return tFound.tResource;
}
