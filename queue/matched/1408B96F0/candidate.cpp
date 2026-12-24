// iblis: std:c++17
// Adds an item to the pending list under the lock, counts it, and queues a job at priority 2 to process the list.
#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd, _InterlockedIncrement)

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
extern char g_000000014166FEE0[];   // 0x000000014166FEE0

struct Callable_1408B96F0
{
    virtual void Destroy(int nFlags);
};

// The posted work: a lambda that captures the owner.
struct Lambda_1408B96F0
{
    char c;                                 // an empty capture: one byte, never set
};
struct Holder_1408B96F0
{
    const void** pVtbl;                           // 0x00
    Lambda_1408B96F0 tLambda;               // 0x08

    Holder_1408B96F0(const Lambda_1408B96F0& t) : tLambda(t)
    {
        pVtbl = (const void**)g_000000014166FEE0;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_1408B96F0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408B96F0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408B96F0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1408B96F0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408B96F0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_1408B96F0*)new (aInline) Holder_1408B96F0(t);
    }
};

struct Job_1408B96F0
{
    void** pVtbl;                           // 0x00
    Storage_1408B96F0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1408B96F0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    void Set(const Lambda_1408B96F0& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_1408B96F0
{
    Job_1408B96F0* pShared;                 // 0x00
    SharedPointer_1408B96F0(Job_1408B96F0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_1408B96F0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};
struct Item_1408B96F0
{
    virtual void Slot0();
    virtual void Delete();
    volatile long nRefs;                    // 0x08
    char unk0x0C[0x14];
    Item_1408B96F0* pNext;                  // 0x20

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
};

struct Ref_1408B96F0
{
    Item_1408B96F0* p;

    Ref_1408B96F0(Item_1408B96F0* pItem) : p(pItem)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Ref_1408B96F0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Delete();
    }
};

struct Owner_1408B96F0
{
    char unk0x00[0x410];
    Item_1408B96F0* pTail;                  // 0x410
    Item_1408B96F0* volatile pHead;         // 0x418  read as volatile: the image loads it into a register to test it
    volatile long nPending;                 // 0x420
    char unk0x424[4];
    _RTL_CRITICAL_SECTION* tLockStorage[5]; // 0x428

    void Push(Item_1408B96F0* pItem);
};

// 0x00000001408B96F0
void Owner_1408B96F0::Push(Item_1408B96F0* pItem)
{
    Ref_1408B96F0 tRef(pItem);
    _InterlockedIncrement(&tRef.p->nRefs);
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)tLockStorage);
    if (!pHead)
        pHead = tRef.p;
    else
        pTail->pNext = tRef.p;
    pTail = tRef.p;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tLockStorage);
    _InterlockedExchangeAdd(&nPending, 1);
    Lambda_1408B96F0 tLambda;
    Pools* pPools = sub_0000000140750C80();
    SharedPointer_1408B96F0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1408B96F0), 8)) Job_1408B96F0(&pPools->tAllocator));
    tJob.pShared->Set(tLambda);
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, 2);
}
