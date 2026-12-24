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
extern char g_000000014163DD30[];   // 0x000000014163DD30

struct RefCount_14025B1A0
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

struct Shared_14025B1A0
{
    void* p;                                // 0x00
    RefCount_14025B1A0* pRep;               // 0x08

    __forceinline Shared_14025B1A0(const Shared_14025B1A0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }

    __forceinline ~Shared_14025B1A0()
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct View_1400F2880;
struct String_1400357E0;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

struct String_14025B1A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the text is in the buffer
    char aBuffer[0xA0];                     // 0x18

    __forceinline String_14025B1A0(const View_1400F2880* pView) { sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(this), pView); }
    __forceinline ~String_14025B1A0()
    {
        if (nCapacity >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Object_14025B3D0;
void sub_000000014025B3D0(Object_14025B3D0* pObject);   // 0x000000014025B3D0

struct Entry_14025D280
{
    Entry_14025D280(const Entry_14025D280& other);   // 0x000000014025D280
};

struct Captures_14025B1A0
{
    void* p00;                              // 0x00
    String_14025B1A0 tName;                 // 0x08
    Shared_14025B1A0 tShared;               // 0xC0

    __forceinline Captures_14025B1A0(void* p, const View_1400F2880* pView, const Shared_14025B1A0& t) : p00(p), tName(pView), tShared(t) {}
};
// The copy that goes into the job: its copy constructor and destructor stand on their own.
struct Lambda_14025B1A0
{
    alignas(8) char aData[0xD0];

    __forceinline Lambda_14025B1A0(const Lambda_14025B1A0& t) { new (this) Entry_14025D280(reinterpret_cast<const Entry_14025D280&>(t)); }
    __forceinline ~Lambda_14025B1A0() { sub_000000014025B3D0(reinterpret_cast<Object_14025B3D0*>(this)); }
};

struct Callable_14025B1A0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14025B1A0
{
    const void* pVtbl;                      // 0x00
    Lambda_14025B1A0 tLambda;               // 0x08

    __forceinline Holder_14025B1A0(Lambda_14025B1A0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014163DD30;
    }
};

struct Storage_14025B1A0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14025B1A0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14025B1A0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14025B1A0&& tFrom)
    {
        Lambda_14025B1A0 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14025B1A0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14025B1A0*)new (pAllocator->Allocate(sizeof(Holder_14025B1A0), 8)) Holder_14025B1A0(std::move(t));
    }
};

struct Job_14025B1A0
{
    void** pVtbl;                           // 0x00
    Storage_14025B1A0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14025B1A0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_14025B1A0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_14025B1A0
{
    Job_14025B1A0* pShared;                 // 0x00

    JobPointer_14025B1A0(Job_14025B1A0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPointer_14025B1A0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline void Submit(Pools* pPools, Lambda_14025B1A0&& tLambda, int nPriority)
{
    JobPointer_14025B1A0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14025B1A0), 8)) Job_14025B1A0(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
}

struct State_14025B1A0
{
    char pad00[0xB8];                       // 0x00, starts with the name
    void* pB8;                              // 0xB8
};

// 0x000000014025B1A0
void sub_000000014025B1A0(State_14025B1A0* pThis, const Shared_14025B1A0* pShared)
{
    Pools* const pPools = sub_0000000140750C80();
    Submit(pPools, reinterpret_cast<Lambda_14025B1A0&&>(Captures_14025B1A0(pThis->pB8, reinterpret_cast<const View_1400F2880*>(pThis), *pShared)), 0);
}
