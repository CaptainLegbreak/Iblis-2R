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
extern void* g_000000014175BE58[];   // 0x000000014175BE58

struct Resource_1408E8660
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
void sub_0000000140917800(void* pMember);   // 0x0000000140917800
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted reference to a resource.
struct ResourceRef_1408E8660
{
    Resource_1408E8660* p;                  // 0x00

    ResourceRef_1408E8660(std::nullptr_t) : p(nullptr) {}
    ResourceRef_1408E8660(const ResourceRef_1408E8660& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ResourceRef_1408E8660(ResourceRef_1408E8660&& t) : p(t.p) { t.p = nullptr; }
    __forceinline ~ResourceRef_1408E8660()
    {
        if (p)
            sub_0000000140917800(p);
    }
};

struct Lookup_1408E8660
{
    ResourceRef_1408E8660 tResource;        // 0x00
    bool bFound;                            // 0x08
};

class Manager_1408E8660
{
public:
    ResourceRef_1408E8660 Open(const char* szPath);
    // noalias: the image keeps the returned pointer in a register across the later calls, so its slot had not escaped here.
    __declspec(noalias) Lookup_1408E8660 sub_00000001408F4ED0(const char* szPath);   // 0x00000001408F4ED0
};

struct Lambda_1408E8660
{
    ResourceRef_1408E8660 tResource;

    Lambda_1408E8660(const ResourceRef_1408E8660& t) : tResource(t) {}
    Lambda_1408E8660(const Lambda_1408E8660& t) : tResource(t.tResource) {}
    Lambda_1408E8660(Lambda_1408E8660&& t) : tResource(std::move(t.tResource)) {}
};

struct Callable_1408E8660
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408E8660
{
    const void* pVtbl;                      // 0x00
    Lambda_1408E8660 tLambda;               // 0x08

    __forceinline Holder_1408E8660(Lambda_1408E8660&& t) : pVtbl(g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014175BE58;
    }
};

struct Storage_1408E8660
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408E8660* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408E8660(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1408E8660&& tFrom)
    {
        Lambda_1408E8660 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408E8660*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1408E8660*)new (aInline) Holder_1408E8660(std::move(t));
    }
};

struct Job_1408E8660
{
    void** pVtbl;                           // 0x00
    Storage_1408E8660 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1408E8660(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_1408E8660&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1408E8660
{
    Job_1408E8660* pShared;                 // 0x00

    JobPointer_1408E8660(Job_1408E8660* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_1408E8660()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, const Lambda_1408E8660& tFrom)
{
    Lambda_1408E8660 tLambda(tFrom);
    JobPointer_1408E8660 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1408E8660), 8)) Job_1408E8660(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 0);
}

// 0x00000001408E8660
ResourceRef_1408E8660 Manager_1408E8660::Open(const char* szPath)
{
    Lookup_1408E8660 tFound = sub_00000001408F4ED0(szPath);
    if (!tFound.tResource.p)
        return nullptr;
    if (tFound.tResource.p->State() != 4 && !tFound.bFound)
        Submit(sub_00000001407C14D0(), Lambda_1408E8660(tFound.tResource));
    return tFound.tResource;
}
