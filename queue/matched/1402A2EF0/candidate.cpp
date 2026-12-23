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
extern char g_000000014172A160[];   // 0x000000014172A160

struct RefCount_1402A2EF0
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

struct Shared_1402A2EF0
{
    void* p;                                // 0x00
    RefCount_1402A2EF0* pRep;               // 0x08

    __forceinline Shared_1402A2EF0(const Shared_1402A2EF0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }

    __forceinline ~Shared_1402A2EF0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct View_140111C30;
struct String_140035890;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct String_1402A2EF0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the text is in the buffer
    char aBuffer[0xA0];                     // 0x18

    __forceinline String_1402A2EF0(const View_140111C30* pView) { sub_0000000140111C30(reinterpret_cast<String_140035890*>(this), pView); }
    __forceinline ~String_1402A2EF0()
    {
        if (nCapacity >= 0)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Object_1402A3120;
void sub_00000001402A3120(Object_1402A3120* pObject);   // 0x00000001402A3120

struct Entry_1402A4FD0
{
    Entry_1402A4FD0(const Entry_1402A4FD0& other);   // 0x00000001402A4FD0
};

struct Captures_1402A2EF0
{
    void* p00;                              // 0x00
    String_1402A2EF0 tName;                 // 0x08
    Shared_1402A2EF0 tShared;               // 0xC0

    __forceinline Captures_1402A2EF0(void* p, const View_140111C30* pView, const Shared_1402A2EF0& t) : p00(p), tName(pView), tShared(t) {}
};
// The copy that goes into the job: its copy constructor and destructor stand on their own.
struct Lambda_1402A2EF0
{
    alignas(8) char aData[0xD0];

    __forceinline Lambda_1402A2EF0(const Lambda_1402A2EF0& t) { new (this) Entry_1402A4FD0(reinterpret_cast<const Entry_1402A4FD0&>(t)); }
    __forceinline ~Lambda_1402A2EF0() { sub_00000001402A3120(reinterpret_cast<Object_1402A3120*>(this)); }
};

struct Callable_1402A2EF0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1402A2EF0
{
    const void* pVtbl;                      // 0x00
    Lambda_1402A2EF0 tLambda;               // 0x08

    __forceinline Holder_1402A2EF0(Lambda_1402A2EF0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014172A160;
    }
};

struct Storage_1402A2EF0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1402A2EF0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1402A2EF0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1402A2EF0&& tFrom)
    {
        Lambda_1402A2EF0 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1402A2EF0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1402A2EF0*)new (pAllocator->Allocate(sizeof(Holder_1402A2EF0), 8)) Holder_1402A2EF0(std::move(t));
    }
};

struct Job_1402A2EF0
{
    void** pVtbl;                           // 0x00
    Storage_1402A2EF0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1402A2EF0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_1402A2EF0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1402A2EF0
{
    Job_1402A2EF0* pShared;                 // 0x00

    JobPointer_1402A2EF0(Job_1402A2EF0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_1402A2EF0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_1402A2EF0&& tLambda, int nPriority)
{
    JobPointer_1402A2EF0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1402A2EF0), 8)) Job_1402A2EF0(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
}

struct State_1402A2EF0
{
    char pad00[0xB8];                       // 0x00, starts with the name
    void* pB8;                              // 0xB8
};

// 0x00000001402A2EF0
void sub_00000001402A2EF0(State_1402A2EF0* pThis, const Shared_1402A2EF0* pShared)
{
    Pools* const pPools = sub_00000001407C14D0();
    Submit(pPools, reinterpret_cast<Lambda_1402A2EF0&&>(Captures_1402A2EF0(pThis->pB8, reinterpret_cast<const View_140111C30*>(pThis), *pShared)), 0);
}
