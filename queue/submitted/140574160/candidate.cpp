// iblis: std:c++17
// When the last pending item is done, queues the follow-up job (a stateless callable) at priority 2 and keeps it in
// the module's current-job slot.
#include <new>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16, _InterlockedExchangeAdd)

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
extern const void* g_0000000141739A70[];   // 0x0000000141739A70

struct Callable_140574160
{
    virtual void Destroy(int nFlags);
};

// The follow-up itself: a lambda without captures.
struct Lambda_140574160
{
    char c;                                 // the empty object's one byte: copied, never set
};
struct Holder_140574160
{
    const void** pVtbl;                           // 0x00
    Lambda_140574160 tLambda;               // 0x08

    Holder_140574160(const Lambda_140574160& t) : tLambda(t)
    {
        pVtbl = g_0000000141739A70;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct Storage_140574160
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140574160* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140574160(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    void Set(const Lambda_140574160& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140574160*)aInline)
                pAllocator->Free(pCallable);
        }
        pCallable = (Callable_140574160*)new (aInline) Holder_140574160(t);
    }
};

struct Job_140574160
{
    void** pVtbl;                           // 0x00
    Storage_140574160 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140574160(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    void Set(const Lambda_140574160& t)
    {
        n2B = 1;
        tCallable.Set(t);
    }
};

struct SharedPointer_00000001406DAFE0
{
    Job_140574160* pShared;                 // 0x00

    SharedPointer_00000001406DAFE0(Job_140574160* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    SharedPointer_00000001406DAFE0(const SharedPointer_00000001406DAFE0& t) : pShared(t.pShared)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedPointer_00000001406DAFE0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};
// Defined here with its verified body: LTCG saw it, so the caller knows it leaves *pOther alone.
// 0x00000001406DAFE0
static __declspec(noinline) SharedPointer_00000001406DAFE0* sub_00000001406DAFE0(SharedPointer_00000001406DAFE0* pThis, const SharedPointer_00000001406DAFE0* pOther)
{
    Job_140574160* pNew = pOther->pShared;
    Job_140574160* pOld = pThis->pShared;
    if (pNew != pOld)
    {
        if (pOld && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
        {
            ((SharedObject*)pOld)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pOld);
        }
        pThis->pShared = pNew;
        if (pNew)
            _InterlockedExchangeAdd16(&pNew->nRefs, 1);
    }
    return pThis;
}

extern long volatile g_0000000141F97520;   // 0x0000000141F97520
struct LockedSharedPointer
{
    char aCriticalSection[0x28];            // 0x00  CRITICAL_SECTION
    SharedPointer_00000001406DAFE0 pShared; // 0x28
    bool bFlag;                             // 0x30
};
extern LockedSharedPointer g_0000000141E29390;   // 0x0000000141E29390

// 0x0000000140574160
void sub_0000000140574160(void* pUnused)
{
    if (_InterlockedExchangeAdd(&g_0000000141F97520, -1) != 1)
        return;
    Lambda_140574160 tLambda[1];            // an array: its stack slot is not shared with tCurrent's
    Pools* pPools = sub_00000001407C14D0();
    SharedPointer_00000001406DAFE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140574160), 8)) Job_140574160(&pPools->tAllocator));
    tJob.pShared->Set(tLambda[0]);
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, 2);
    SharedPointer_00000001406DAFE0 tQueued(tJob);
    SharedPointer_00000001406DAFE0 tCurrent(tQueued);
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&g_0000000141E29390);
    sub_00000001406DAFE0(&g_0000000141E29390.pShared, &tCurrent);
    g_0000000141E29390.bFlag = false;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&g_0000000141E29390);
}
