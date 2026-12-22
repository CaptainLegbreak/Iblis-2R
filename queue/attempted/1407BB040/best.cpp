// iblis: std:c++17
#include <new>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Queue_1407C1130;
struct PoolAllocatorTable_1407BB040
{
    void* pfnSlot0;
    void* (*pfnAllocate)(PoolAllocator* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign)
    {
        PoolAllocator* o_pAllocator = &tAllocator;
        PoolAllocator*& pAllocator = o_pAllocator;
        PoolAllocatorTable_1407BB040* pTable = *(PoolAllocatorTable_1407BB040**)pAllocator;
        return pTable->pfnAllocate(pAllocator, nSize, nAlign);
    }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* g_00000001417535E0[];   // 0x00000001417535E0

struct Callable_1407BB040
{
    virtual void Destroy(int nFlags);
};

// The job's lambda: a number and the object to work on.
struct Lambda_1407BB040
{
    int nValue;                             // 0x00
    void* pObject;                          // 0x08
};
struct Holder_1407BB040
{
    const void** pVtbl;                     // 0x00
    Lambda_1407BB040 tLambda;               // 0x08

    Holder_1407BB040(const Lambda_1407BB040& t) : tLambda(t)
    {
        pVtbl = g_00000001417535E0;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

// Holds the callable inline when it fits, otherwise in a block from the pool.
struct Storage_1407BB040
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1407BB040* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1407BB040(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_1407BB040& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1407BB040*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1407BB040*)new (pAllocator->Allocate(sizeof(Holder_1407BB040), 8)) Holder_1407BB040(t);
    }
};

struct Job_1407BB040
{
    void** pVtbl;                           // 0x00
    Storage_1407BB040 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1407BB040(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(const Lambda_1407BB040& t)
    {
        n2B = 2;
        tCallable.Set(t);
    }
};

struct JobPtr_1407BB040
{
    Job_1407BB040* pShared;                 // 0x00

    JobPtr_1407BB040(Job_1407BB040* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~JobPtr_1407BB040()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

struct Heap_1407BB040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* pMemory);       // 0x10
};

struct Held_1407BB040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual Heap_1407BB040* GetHeap();      // 0x50
};

struct HeldPtr_1407BB040
{
    Held_1407BB040* p;                      // 0x00
    static void Delete(Held_1407BB040* pOld) { pOld->GetHeap()->Free(pOld); }
    void Reset()
    {
        if (p)
        {
            Held_1407BB040* pOld = p; pOld->GetHeap()->Free(pOld);
            p = nullptr;
        } 
    }
};

struct Object_1407BB040
{
    char aUnk00[0x10];
    HeldPtr_1407BB040 tHeld;                  // 0x10
};

// Drops what the object holds, then queues a job that works on it with the number.
// 0x00000001407BB040
void sub_00000001407BB040(int nValue, Object_1407BB040* pObject)
{
    pObject->tHeld.Reset();
    {
        struct W_pPools_2 { Pools* v; }; W_pPools_2 w_pPools; w_pPools.v = sub_00000001407C14D0();
        Lambda_1407BB040 tLambda = { nValue, pObject }; 
        JobPtr_1407BB040 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1407BB040), 8)) Job_1407BB040(&w_pPools.v->tAllocator));
        tJob.pShared->Set(tLambda);
        sub_00000001407C1130(w_pPools.v->pQueue, (Job_1407C1130*)tJob.pShared, 0);
    } 
}
