// iblis: std:c++17
// Queues a job that runs a moved-in callable (64 bytes of state and a 300-character wide string) at priority 2 and
// returns the job's handle.
#include <new>
#include <utility>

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

struct Queue_140750900;
struct Job_140750900;
void sub_0000000140750900(Queue_140750900* pQueue, Job_140750900* pJob, int nPriority);   // 0x0000000140750900

struct GlobalAllocator_140533C80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

extern void* g_000000014162BDD0[];   // 0x000000014162BDD0
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const char g_000000014166C740[];   // 0x000000014166C740
extern void* g_000000014166C8D8[];   // 0x000000014166C8D8

// A wide string with room for 300 characters in place; a negative capacity marks the local buffer.
struct WideString_000000014084FB80
{
    char32_t* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char32_t aBuffer[300];                  // 0x18

    WideString_000000014084FB80(WideString_000000014084FB80&& t);   // 0x000000014084FB80
    __forceinline ~WideString_000000014084FB80()
    {
        if (nCapacity >= 0 && pData)
            reinterpret_cast<GlobalAllocator_140533C80*>(&g_0000000141C1DCD0)->Free(pData);
    }
};

struct State_14084BAB0
{
    unsigned long long a[8];
};

struct Lambda_14084BAB0
{
    State_14084BAB0 tState;                 // 0x00
    WideString_000000014084FB80 sText;      // 0x40

    __forceinline Lambda_14084BAB0(Lambda_14084BAB0&& t) : tState(t.tState), sText(std::move(t.sText)) {}
};

struct Callable_14053E500
{
    virtual void Destroy(int nFlags);
};

struct Holder_14084BAB0
{
    const void* pVtbl;                      // 0x00
    Lambda_14084BAB0 tLambda;               // 0x08

    __forceinline Holder_14084BAB0(Lambda_14084BAB0&& t) : pVtbl((const char*)g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014166C740;
    }
};

struct Storage_14053E500
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_14053E500* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_14053E500(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_14084BAB0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_14053E500*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_14053E500*)new (pAllocator->Allocate(sizeof(Holder_14084BAB0), 8)) Holder_14084BAB0(std::move(t));
    }
};

struct JobBase_14084BAB0
{
    void** pVtbl;                           // 0x00
    Storage_14053E500 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38

    JobBase_14084BAB0(PoolAllocator* p, void** pType) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = pType;
    }
    __forceinline void Set(Lambda_14084BAB0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct alignas(16) Vector4_14084BAB0
{
    float x, y, z, w;
};

// A string with room for 300 characters in place.
struct String_14084BAB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[300];                      // 0x18

    String_14084BAB0() : pData(aBuffer), nCapacity((long long)0x800000000000012C) {}
};

struct Job_14084BAB0 : JobBase_14084BAB0
{
    Vector4_14084BAB0 tMin;                 // 0x40
    Vector4_14084BAB0 tMax;                 // 0x50
    String_14084BAB0 sName;                 // 0x60

    Job_14084BAB0(PoolAllocator* p) : JobBase_14084BAB0(p, g_000000014166C8D8)
    {
        tMin = { 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f };
        tMax = { -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f };
        sName.nSize = 0;
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct SharedPointer_000000014066B3B0
{
    JobBase_14084BAB0* pShared;                 // 0x00

    SharedPointer_000000014066B3B0(JobBase_14084BAB0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
};

struct Pools;
Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Pools
{
    char pad000[0x1A0];
    Queue_140750900* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
    SharedPointer_000000014066B3B0 sub_000000014084BAB0(Lambda_14084BAB0&& tLambda);
};

// 0x000000014084BAB0
SharedPointer_000000014066B3B0 Pools::sub_000000014084BAB0(Lambda_14084BAB0&& tLambda)
{
    SharedPointer_000000014066B3B0 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_14084BAB0), 16)) Job_14084BAB0(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_14084BAB0 t(std::move(tLambda));
        tJob.pShared->tCallable.Set(std::move(t));
    }
    sub_0000000140750900(pQueue, (Job_140750900*)tJob.pShared, 2);
    return tJob;
}
