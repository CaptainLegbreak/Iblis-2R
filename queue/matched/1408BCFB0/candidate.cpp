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

struct Queue_1407C1130;
struct Job_1407C1130;
void sub_00000001407C1130(Queue_1407C1130* pQueue, Job_1407C1130* pJob, int nPriority);   // 0x00000001407C1130

struct GlobalAllocator_1405A25B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

extern void* g_0000000141717C38[];   // 0x0000000141717C38
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_00000001417598C8[];   // 0x00000001417598C8
extern void* g_0000000141759A78[];   // 0x0000000141759A78

// A wide string with room for 300 characters in place; a negative capacity marks the local buffer.
struct WideString_00000001408C1080
{
    char32_t* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char32_t aBuffer[300];                  // 0x18

    WideString_00000001408C1080(WideString_00000001408C1080&& t);   // 0x00000001408C1080
    __forceinline ~WideString_00000001408C1080()
    {
        if (nCapacity >= 0 && pData)
            reinterpret_cast<GlobalAllocator_1405A25B0*>(&g_0000000141D0CEA0)->Free(pData);
    }
};

struct State_1408BCFB0
{
    unsigned long long a[8];
};

struct Lambda_1408BCFB0
{
    State_1408BCFB0 tState;                 // 0x00
    WideString_00000001408C1080 sText;      // 0x40

    __forceinline Lambda_1408BCFB0(Lambda_1408BCFB0&& t) : tState(t.tState), sText(std::move(t.sText)) {}
};

struct Callable_1405ACE30
{
    virtual void Destroy(int nFlags);
};

struct Holder_1408BCFB0
{
    const void* pVtbl;                      // 0x00
    Lambda_1408BCFB0 tLambda;               // 0x08

    __forceinline Holder_1408BCFB0(Lambda_1408BCFB0&& t) : pVtbl((const char*)g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_00000001417598C8;
    }
};

struct Storage_1405ACE30
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405ACE30* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405ACE30(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1408BCFB0&& t)
    {
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405ACE30*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405ACE30*)new (pAllocator->Allocate(sizeof(Holder_1408BCFB0), 8)) Holder_1408BCFB0(std::move(t));
    }
};

struct JobBase_1408BCFB0
{
    void** pVtbl;                           // 0x00
    Storage_1405ACE30 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38

    JobBase_1408BCFB0(PoolAllocator* p, void** pType) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = pType;
    }
    __forceinline void Set(Lambda_1408BCFB0&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct alignas(16) Vector4_1408BCFB0
{
    float x, y, z, w;
};

// A string with room for 300 characters in place.
struct String_1408BCFB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[300];                      // 0x18

    String_1408BCFB0() : pData(aBuffer), nCapacity((long long)0x800000000000012C) {}
};

struct Job_1408BCFB0 : JobBase_1408BCFB0
{
    Vector4_1408BCFB0 tMin;                 // 0x40
    Vector4_1408BCFB0 tMax;                 // 0x50
    String_1408BCFB0 sName;                 // 0x60

    Job_1408BCFB0(PoolAllocator* p) : JobBase_1408BCFB0(p, g_0000000141759A78)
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

struct SharedPointer_00000001406DAFE0
{
    JobBase_1408BCFB0* pShared;                 // 0x00

    SharedPointer_00000001406DAFE0(JobBase_1408BCFB0* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
};

struct Pools;
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Pools
{
    char pad000[0x1A0];
    Queue_1407C1130* pQueue;                // 0x1A0
    PoolAllocator tAllocator;               // 0x1A8

    void* Allocate(unsigned long long nSize, unsigned long long nAlign) { return tAllocator.Allocate(nSize, nAlign); }
    SharedPointer_00000001406DAFE0 sub_00000001408BCFB0(Lambda_1408BCFB0&& tLambda);
};

// 0x00000001408BCFB0
SharedPointer_00000001406DAFE0 Pools::sub_00000001408BCFB0(Lambda_1408BCFB0&& tLambda)
{
    SharedPointer_00000001406DAFE0 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_1408BCFB0), 16)) Job_1408BCFB0(&tAllocator));
    tJob.pShared->n2B = 1;
    {
        Lambda_1408BCFB0 t(std::move(tLambda));
        tJob.pShared->tCallable.Set(std::move(t));
    }
    sub_00000001407C1130(pQueue, (Job_1407C1130*)tJob.pShared, 2);
    return tJob;
}
