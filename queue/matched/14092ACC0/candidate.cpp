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
extern char g_000000014175CDB0[];   // 0x000000014175CDB0

struct Callable_14092ACC0
{
    virtual void Destroy(int nFlags);
};

// The posted work: a lambda that captures the owner.
struct Lambda_14092ACC0
{
    char c;                                 // an empty capture: one byte, never set
};
struct Holder_14092ACC0
{
    const void** pVtbl;                           // 0x00
    Lambda_14092ACC0 tLambda;               // 0x08

    Holder_14092ACC0(const Lambda_14092ACC0& t) : tLambda(t)
    {
        pVtbl = (const void**)g_000000014175CDB0;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_14092ACC0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14092ACC0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14092ACC0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_14092ACC0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14092ACC0*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_14092ACC0*)new (aInline) Holder_14092ACC0(t);
    }
};

struct Job_14092ACC0
{
    void** pVtbl;                           // 0x00
    Storage_14092ACC0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_14092ACC0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(const Lambda_14092ACC0& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_14092ACC0
{
    Job_14092ACC0* pShared;                 // 0x00
    SharedPointer_14092ACC0(Job_14092ACC0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_14092ACC0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};
struct Item_14092ACC0
{
    virtual void Slot0();
    virtual void Delete();
    volatile long nRefs;                    // 0x08
    char unk0x0C[0x14];
    Item_14092ACC0* pNext;                  // 0x20

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
};

struct Ref_14092ACC0
{
    Item_14092ACC0* p;

    Ref_14092ACC0(Item_14092ACC0* pItem) : p(pItem)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Ref_14092ACC0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Delete();
    }
};

struct Owner_14092ACC0
{
    char unk0x00[0x410];
    Item_14092ACC0* pTail;                  // 0x410
    Item_14092ACC0* volatile pHead;         // 0x418  read as volatile: the image loads it into a register to test it
    volatile long nPending;                 // 0x420
    char unk0x424[4];
    _RTL_CRITICAL_SECTION* tLockStorage[5]; // 0x428

    void Push(Item_14092ACC0* pItem);
};

// 0x000000014092ACC0
void Owner_14092ACC0::Push(Item_14092ACC0* pItem)
{
    Ref_14092ACC0 tRef(pItem);
    _InterlockedIncrement(&tRef.p->nRefs);
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)tLockStorage);
    if (!pHead)
        pHead = tRef.p;
    else
        pTail->pNext = tRef.p;
    pTail = tRef.p;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tLockStorage);
    _InterlockedExchangeAdd(&nPending, 1);
    Lambda_14092ACC0 tLambda;
    Pools* pPools = sub_00000001407C14D0();
    SharedPointer_14092ACC0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_14092ACC0), 8)) Job_14092ACC0(&pPools->tAllocator));
    tJob.pShared->Set(tLambda);
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 2);
}
