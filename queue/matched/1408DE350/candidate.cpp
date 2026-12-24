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
extern const char g_00000001416710C8[];   // 0x00000001416710C8

struct Resource_1408DE350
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
void Release(void* pMember);   // 0x00000001408869A0
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted reference to a resource.
struct ResourceRef_1408DE350
{
    Resource_1408DE350* p;                  // 0x00

    ResourceRef_1408DE350(std::nullptr_t) : p(nullptr) {}
    ResourceRef_1408DE350(const ResourceRef_1408DE350& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ResourceRef_1408DE350(ResourceRef_1408DE350&& t) : p(t.p) { t.p = nullptr; }
    __forceinline ~ResourceRef_1408DE350()
    {
        if (p)
            Release(p);
    }
};

struct Lookup_1408DE350
{
    ResourceRef_1408DE350 tResource;        // 0x00
    bool bFound;                            // 0x08
};

class Manager_1408DE350
{
public:
    ResourceRef_1408DE350 Open(const char* szPath);
    // noalias: the image keeps the returned pointer in a register across the later calls, so its slot had not escaped here.
    __declspec(noalias) Lookup_1408DE350 sub_00000001408DE760(const char* szPath);   // 0x00000001408DE760
};

struct Lambda_1408DE350
{
    ResourceRef_1408DE350 tResource;

    Lambda_1408DE350(const ResourceRef_1408DE350& t) : tResource(t) {}
    Lambda_1408DE350(const Lambda_1408DE350& t) : tResource(t.tResource) {}
    Lambda_1408DE350(Lambda_1408DE350&& t) : tResource(std::move(t.tResource)) {}
};

struct Callable_1408DE350
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408DE350
{
    const void* pVtbl;                      // 0x00
    Lambda_1408DE350 tLambda;               // 0x08

    __forceinline Holder_1408DE350(Lambda_1408DE350&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_00000001416710C8;
    }
};

struct Storage_1408DE350
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408DE350* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408DE350(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1408DE350&& tFrom)
    {
        Lambda_1408DE350 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408DE350*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1408DE350*)new (aInline) Holder_1408DE350(std::move(t));
    }
};

struct Job_1408DE350
{
    void** pVtbl;                           // 0x00
    Storage_1408DE350 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1408DE350(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_1408DE350&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1408DE350
{
    Job_1408DE350* pShared;                 // 0x00

    JobPointer_1408DE350(Job_1408DE350* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_1408DE350()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, const Lambda_1408DE350& tFrom)
{
    Lambda_1408DE350 tLambda(tFrom);
    JobPointer_1408DE350 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1408DE350), 8)) Job_1408DE350(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 0);
}

// 0x00000001408DE350
ResourceRef_1408DE350 Manager_1408DE350::Open(const char* szPath)
{
    Lookup_1408DE350 tFound = sub_00000001408DE760(szPath);
    if (!tFound.tResource.p)
        return nullptr;
    if (tFound.tResource.p->State() != 4 && !tFound.bFound)
        Submit(sub_0000000140750C80(), Lambda_1408DE350(tFound.tResource));
    return tFound.tResource;
}
