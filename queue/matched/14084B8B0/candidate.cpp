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

struct Queue_140750900;
struct JobPointer_14084B8B0;
struct Task_14084B8B0;
struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    JobPointer_14084B8B0 Run(Task_14084B8B0&& tTask);
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

extern void* g_000000014166C8D8[];   // 0x000000014166C8D8
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014166CE38[];   // 0x000000014166CE38

extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// A vector of ints with room for 300 of its own.
struct IntVector_14084B8B0
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the buffer below
    int aBuffer[300];                       // 0x18

    __forceinline IntVector_14084B8B0(IntVector_14084B8B0&& t);
    __forceinline ~IntVector_14084B8B0()
    {
        if (nCapacity >= 0 && pData)
            reinterpret_cast<PoolAllocator*>(&g_0000000141C1DCD0)->Free(pData);
    }
};
struct sub_00000001408547F0_Tail;
void WideString_000000014084FB80(sub_00000001408547F0_Tail* pDest, const sub_00000001408547F0_Tail* pSource);   // 0x000000014084FB80
IntVector_14084B8B0::IntVector_14084B8B0(IntVector_14084B8B0&& t) { WideString_000000014084FB80((sub_00000001408547F0_Tail*)this, (const sub_00000001408547F0_Tail*)&t); }

struct Block_14084B8B0 { float a[4][4]; };

struct Task_14084B8B0
{
    Block_14084B8B0 tBlock;                  // 0x00
    IntVector_14084B8B0 tItems;              // 0x40

    __forceinline Task_14084B8B0(Task_14084B8B0&& t) : tBlock(t.tBlock), tItems(std::move(t.tItems)) {}
};

struct Callable_14084B8B0
{
    virtual void Destroy(int nFlags);
};

struct Holder_14084B8B0
{
    const void* pVtbl;                      // 0x00
    Task_14084B8B0 tLambda;               // 0x08

    __forceinline Holder_14084B8B0(Task_14084B8B0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014166CE38;
    }
};

struct Storage_14084B8B0
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14084B8B0* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14084B8B0(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Task_14084B8B0& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14084B8B0*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14084B8B0*)new (pAllocator->Allocate(sizeof(Holder_14084B8B0), 8)) Holder_14084B8B0(std::move(t));
    }
};

struct Job_14084B8B0
{
    void** pVtbl;                           // 0x00
    Storage_14084B8B0 tCallable;            // 0x08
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

    Job_14084B8B0(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014166C8D8;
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

struct JobPointer_14084B8B0
{
    Job_14084B8B0* pShared;                 // 0x00

    JobPointer_14084B8B0(Job_14084B8B0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    __forceinline void Set(Task_14084B8B0&& tFrom)
    {
        pShared->n2B = 1;
        Task_14084B8B0 t(std::move(tFrom));
        pShared->tCallable.Set(t);
    }
    ~JobPointer_14084B8B0()
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

// 0x000000014084B8B0
JobPointer_14084B8B0 Pools::Run(Task_14084B8B0&& tTask)
{
    JobPointer_14084B8B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14084B8B0), 16)) Job_14084B8B0(&tAllocator));
    tJob.Set(std::move(tTask));
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 2);
    return tJob;
}
