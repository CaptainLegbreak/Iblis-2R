// iblis: std:c++17
// Queues a job that runs a callable made from the arguments.
#include <new>
#include <utility>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedCompareExchange)

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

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
extern void* g_000000014173CD70[];   // 0x000000014173CD70

struct Part_140650700
{
    int aData[9];                           // 0x00
};
struct Lambda_140650700
{
    Part_140650700 a;                       // 0x00
    Part_140650700 b;                       // 0x24
    
};

struct Callable_140650700
{
    virtual void Destroy(int nFlags);
};

struct Holder_140650700
{
    const void* pVtbl;                      // 0x00
    Lambda_140650700 tLambda;               // 0x08

    __forceinline Holder_140650700(Lambda_140650700&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        std::launder(this)->pVtbl = g_000000014173CD70;
    } 
};

struct Storage_140650700
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140650700* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140650700(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140650700&& tFrom)
    {
        Lambda_140650700 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140650700*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140650700*)new (pAllocator->Allocate(sizeof(Holder_140650700), 8)) Holder_140650700(std::move(t));
    }
};

struct Job_140650700
{
    void** pVtbl;                           // 0x00
    Storage_140650700 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140650700(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_140650700&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_140650700
{
    Job_140650700* pShared;                 // 0x00

    JobPointer_140650700(Job_140650700* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_140650700()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_140650700&& tLambda, int nPriority)
{
    JobPointer_140650700 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140650700), 8)) Job_140650700(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
}

struct Unk1415B6460
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    bool bSet;                              // 0x10
};
extern Unk1415B6460 g_0000000141F9BFF0;   // 0x0000000141F9BFF0
// iblis: differs the whole object, its flag included, is set up here
extern void* g_000000014173CD88[];   // 0x000000014173CD88
void sub_00000001415B6460();   // 0x00000001415B6460
extern "C" int __cdecl atexit(void (__cdecl* pFunction)());
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Initializer_140650700
{
    __forceinline Initializer_140650700()
    {
        memset(&g_0000000141F9BFF0, 0, sizeof(g_0000000141F9BFF0));
        g_0000000141F9BFF0.bSet = true;
        g_0000000141F9BFF0.pVtbl = g_000000014173CD88;
        atexit(sub_00000001415B6460);
    }
};

// 0x0000000140650700
void sub_0000000140650700(const Part_140650700* pA, const Part_140650700* pB)
{
    static Initializer_140650700 s_tInit;
    Pools* const pPools = sub_00000001407C14D0();
    Submit(pPools, Lambda_140650700{ *pA, *pB }, 0);
}
