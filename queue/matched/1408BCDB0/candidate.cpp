// iblis: std:c++17
// Makes a job that runs a task over a list of items (a matrix and the item indexes), queues it and returns it.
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
struct JobPointer_1408BCDB0;
struct Task_1408BCDB0;
struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_1408BCDB0 Run(Task_1408BCDB0&& tTask);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

extern void* g_0000000141759A78[];   // 0x0000000141759A78
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141759FD0[];   // 0x0000000141759FD0

extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// A vector of ints with room for 300 of its own.
struct IntVector_1408BCDB0
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the buffer below
    int aBuffer[300];                       // 0x18

    __forceinline IntVector_1408BCDB0(IntVector_1408BCDB0&& t);
    __forceinline ~IntVector_1408BCDB0()
    {
        if (nCapacity >= 0 && pData)
            reinterpret_cast<PoolAllocator*>(&g_0000000141D0CEA0)->Free(pData);
    }
};
struct sub_00000001408C5CF0_Tail;
void WideString_00000001408C1080(sub_00000001408C5CF0_Tail* pDest, const sub_00000001408C5CF0_Tail* pSource);   // 0x00000001408C1080
IntVector_1408BCDB0::IntVector_1408BCDB0(IntVector_1408BCDB0&& t) { WideString_00000001408C1080((sub_00000001408C5CF0_Tail*)this, (const sub_00000001408C5CF0_Tail*)&t); }

struct Block_1408BCDB0 { float a[4][4]; };

struct Task_1408BCDB0
{
    Block_1408BCDB0 tBlock;                  // 0x00
    IntVector_1408BCDB0 tItems;              // 0x40

    __forceinline Task_1408BCDB0(Task_1408BCDB0&& t) : tBlock(t.tBlock), tItems(std::move(t.tItems)) {}
};

struct Callable_1408BCDB0
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408BCDB0
{
    const void* pVtbl;                      // 0x00
    Task_1408BCDB0 tLambda;               // 0x08

    __forceinline Holder_1408BCDB0(Task_1408BCDB0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_0000000141759FD0;
    }
};

struct Storage_1408BCDB0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1408BCDB0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1408BCDB0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Task_1408BCDB0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1408BCDB0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1408BCDB0*)new (pAllocator->Allocate(sizeof(Holder_1408BCDB0), 8)) Holder_1408BCDB0(std::move(t));
    }
};

struct Job_1408BCDB0
{
    void** pVtbl;                           // 0x00
    Storage_1408BCDB0 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    float vMin[4];                          // 0x40
    float vMax[4];                          // 0x50
    char* pText;                            // 0x60
    unsigned long long nSize;               // 0x68
    unsigned long long nCapacity;           // 0x70, top bit set: the buffer below
    char aBuffer[0x138];                    // 0x78

    Job_1408BCDB0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141759A78;
        pText = aBuffer;
        nCapacity = 0x800000000000012Cull;
        vMin[0] = 3.402823466e+38f;
        vMin[1] = 3.402823466e+38f;
        vMin[2] = 3.402823466e+38f;
        vMin[3] = 3.402823466e+38f;
        vMax[0] = -3.402823466e+38f;
        vMax[1] = -3.402823466e+38f;
        vMax[2] = -3.402823466e+38f;
        vMax[3] = -3.402823466e+38f;
        nSize = 0;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1408BCDB0
{
    Job_1408BCDB0* pShared;                 // 0x00

    JobPointer_1408BCDB0(Job_1408BCDB0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    __forceinline void Set(Task_1408BCDB0&& tFrom)
    {
        pShared->n2B = 1;
        Task_1408BCDB0 t(std::move(tFrom));
        pShared->tCallable.Set(t);
    }
    ~JobPointer_1408BCDB0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

// 0x00000001408BCDB0
JobPointer_1408BCDB0 Pools::Run(Task_1408BCDB0&& tTask)
{
    JobPointer_1408BCDB0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1408BCDB0), 16)) Job_1408BCDB0(&tAllocator));
    tJob.Set(std::move(tTask));
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 2);
    return tJob;
}
