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
extern const char g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_000000014173BDA0[];   // 0x000000014173BDA0

struct Object_140616450;
struct Lambda_140616450
{
    void* pOwner;                           // 0x00
    Object_140616450* pObject;              // 0x08
    float fTime;                            // 0x10
};

struct Callable_140616450
{
    virtual void Destroy(int nFlags);
};

struct Holder_140616450
{
    const void* pVtbl;                      // 0x00
    Lambda_140616450 tLambda;               // 0x08

    __forceinline Holder_140616450(Lambda_140616450&& t) : pVtbl(g_0000000141717B20), tLambda(std::move(t))
    {
        pVtbl = g_000000014173BDA0;
    }
};

struct Storage_140616450
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_140616450* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_140616450(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_140616450&& tFrom)
    {
        Lambda_140616450 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_140616450*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_140616450*)new (pAllocator->Allocate(sizeof(Holder_140616450), 8)) Holder_140616450(std::move(t));
    }
};

struct Job_140616450
{
    void** pVtbl;                           // 0x00
    Storage_140616450 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_140616450(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_0000000141717C38;
    }
    __forceinline void Set(Lambda_140616450&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_140616450
{
    Job_140616450* pShared;                 // 0x00

    JobPointer_140616450(Job_140616450* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_140616450(JobPointer_140616450&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    JobPointer_140616450& operator=(JobPointer_140616450&& t)
    {
        Release();
        pShared = t.pShared;
        t.pShared = nullptr;
        return *this;
    }
    ~JobPointer_140616450() { Release(); }
    __forceinline void Release()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

__forceinline JobPointer_140616450 Submit(Pools* pPools, Lambda_140616450&& tLambda, int nPriority)
{
    JobPointer_140616450 tJob(new (sub_00000001407C14D0()->Allocate(sizeof(Job_140616450), 8)) Job_140616450(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_00000001407C1130(pPools->pQueue, (Job_1407C1130*)tJob.pShared, nPriority);
    return tJob;
}

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);
#pragma intrinsic(_mm_storeu_ps)

struct Vec4_140644A30 { float x, y, z, w; };
struct Record_140568800
{
    char pad00[0x40];
    Vec4_140644A30 tSource;                 // 0x40
    char pad50[0x20];
    Vec4_140644A30 tVector;                 // 0x70
};
struct Registry_140568800;
struct Front_140616450
{
    char pad00[0x68];
};
struct Entities_140616450
{
    void* pEntities;                        // 0x68
};
struct Registry_140616450 : Front_140616450, Entities_140616450
{
};
__forceinline void** Address(Entities_140616450* p) { return reinterpret_cast<void**>(p); }
void* sub_00000001406DB100();   // 0x00000001406DB100
bool sub_0000000140645170(void* pEntities, unsigned int nEntity);   // 0x0000000140645170
bool sub_0000000140644470(void** ppEntities, unsigned int nEntity);   // 0x0000000140644470
Record_140568800* sub_0000000140568800(Registry_140568800* pRegistry, unsigned int nHandle);   // 0x0000000140568800
__m128 sub_0000000140BCBD60(const Vec4_140644A30* pSource);   // 0x0000000140BCBD60
extern const __m128 g_0000000141658CE0;   // 0x0000000141658CE0
extern int g_0000000141F6F084;   // 0x0000000141F6F084

struct State_140616450
{
    char pad00[0x18];
    int nDelay;                             // 0x18, frames until the next update
    char pad1C[0x2C];
    void* p48;                              // 0x48
    char pad50[0x20];
    unsigned int nEntity;                   // 0x70
    char pad74[0xC];
    Vec4_140644A30 tVector;                 // 0x80
    Vec4_140644A30 tValue;                  // 0x90
    Vec4_140644A30 tDefault;                // 0xA0
};
struct Object_140616450
{
    char pad00[0x20];
    State_140616450* pState;                // 0x20
    void* p28;
    JobPointer_140616450 tJob;              // 0x30
};

// 0x0000000140616450
void sub_0000000140616450(void* pOwner, Object_140616450* pObject, float fTime)
{
    State_140616450* pState = pObject->pState;
    if (!pState)
        return;
    if (pState->p48)
    {
        Registry_140616450* const pRegistry = static_cast<Registry_140616450*>(sub_00000001406DB100());
        if (sub_0000000140645170(pRegistry->pEntities, pState->nEntity) || sub_0000000140644470(&pRegistry->pEntities, pState->nEntity))
            pState->nDelay = pState->nDelay == 0 ? g_0000000141F6F084++ % 16 : pState->nDelay - 1;
        else if (pState->nDelay > 0)
            pState->nDelay = 0;
        const Record_140568800* const pRecord = sub_0000000140568800(reinterpret_cast<Registry_140568800*>(&pRegistry->pEntities), pState->nEntity);
        pState->tVector = pRecord->tVector;
        const __m128 vValue = sub_0000000140BCBD60(&pRecord->tSource);
        _mm_storeu_ps(&pState->tDefault.x, g_0000000141658CE0);
        _mm_storeu_ps(&pState->tValue.x, vValue);
    }
    if (pObject->pState->nDelay == 0)
    {
        Pools* const pPools = sub_00000001407C14D0();
        pObject->tJob = Submit(pPools, Lambda_140616450{ pOwner, pObject, fTime }, 2);
    }
}
