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
extern const char g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_000000014164F280[];   // 0x000000014164F280

struct Object_1405A7460;
struct Lambda_1405A7460
{
    void* pOwner;                           // 0x00
    Object_1405A7460* pObject;              // 0x08
    float fTime;                            // 0x10
};

struct Callable_1405A7460
{
    virtual void Destroy(int nFlags);
};

struct Holder_1405A7460
{
    const void* pVtbl;                      // 0x00
    Lambda_1405A7460 tLambda;               // 0x08

    __forceinline Holder_1405A7460(Lambda_1405A7460&& t) : pVtbl(g_000000014162BCF0), tLambda(std::move(t))
    {
        pVtbl = g_000000014164F280;
    }
};

struct Storage_1405A7460
{
    PoolAllocator* pAllocator;              // 0x00
    Callable_1405A7460* pCallable;          // 0x08
    char aInline[0x10];                     // 0x10

    Storage_1405A7460(PoolAllocator* p) : pAllocator(p), pCallable(nullptr) {}
    __forceinline void Set(Lambda_1405A7460&& tFrom)
    {
        Lambda_1405A7460 t(std::move(tFrom));
        if (pCallable)
        {
            pCallable->Destroy(0);
            if (pCallable != (Callable_1405A7460*)aInline)
                pAllocator->Free(pCallable);
            pCallable = nullptr;
        }
        pCallable = (Callable_1405A7460*)new (pAllocator->Allocate(sizeof(Holder_1405A7460), 8)) Holder_1405A7460(std::move(t));
    }
};

struct Job_1405A7460
{
    void** pVtbl;                           // 0x00
    Storage_1405A7460 tCallable;            // 0x08
    short nRefs;                            // 0x28
    char n2A;                               // 0x2A
    char n2B;                               // 0x2B
    void* pNext;                            // 0x30
    void* pPrev;                            // 0x38
    char pad40[8];

    Job_1405A7460(PoolAllocator* p) : tCallable(p)
    {
        nRefs = 0;
        n2A = 0;
        n2B = 1;
        pPrev = nullptr;
        pNext = nullptr;
        pVtbl = g_000000014162BDD0;
    }
    __forceinline void Set(Lambda_1405A7460&& t)
    {
        n2B = 1;
        tCallable.Set(std::move(t));
    }
};

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
};

struct JobPointer_1405A7460
{
    Job_1405A7460* pShared;                 // 0x00

    JobPointer_1405A7460(Job_1405A7460* p) : pShared(p)
    {
        _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    JobPointer_1405A7460(JobPointer_1405A7460&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    JobPointer_1405A7460& operator=(JobPointer_1405A7460&& t)
    {
        Release();
        pShared = t.pShared;
        t.pShared = nullptr;
        return *this;
    }
    ~JobPointer_1405A7460() { Release(); }
    __forceinline void Release()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            ((SharedObject*)pShared)->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

__forceinline JobPointer_1405A7460 Submit(Pools* pPools, Lambda_1405A7460&& tLambda, int nPriority)
{
    JobPointer_1405A7460 tJob(new (sub_0000000140750C80()->Allocate(sizeof(Job_1405A7460), 8)) Job_1405A7460(&pPools->tAllocator));
    tJob.pShared->Set(std::move(tLambda));
    sub_0000000140750900(pPools->pQueue, (Job_140750900*)tJob.pShared, nPriority);
    return tJob;
}

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);
#pragma intrinsic(_mm_storeu_ps)

struct Vec4_1405D50C0 { float x, y, z, w; };
struct Record_1404F9DF0
{
    char pad00[0x40];
    Vec4_1405D50C0 tSource;                 // 0x40
    char pad50[0x20];
    Vec4_1405D50C0 tVector;                 // 0x70
};
struct Registry_1404F9DF0;
struct Front_1405A7460
{
    char pad00[0x68];
};
struct Entities_1405A7460
{
    void* pEntities;                        // 0x68
};
struct Registry_1405A7460 : Front_1405A7460, Entities_1405A7460
{
};
__forceinline void** Address(Entities_1405A7460* p) { return reinterpret_cast<void**>(p); }
void* sub_000000014066B4D0();   // 0x000000014066B4D0
bool sub_00000001405D5800(void* pEntities, unsigned int nEntity);   // 0x00000001405D5800
bool sub_00000001405D4B00(void** ppEntities, unsigned int nEntity);   // 0x00000001405D4B00
Record_1404F9DF0* sub_00000001404F9DF0(Registry_1404F9DF0* pRegistry, unsigned int nHandle);   // 0x00000001404F9DF0
__m128 sub_0000000140B519C0(const Vec4_1405D50C0* pSource);   // 0x0000000140B519C0
extern const __m128 g_0000000141576F50;   // 0x0000000141576F50
extern int g_0000000141E7FDD4;   // 0x0000000141E7FDD4

struct State_1405A7460
{
    char pad00[0x18];
    int nDelay;                             // 0x18, frames until the next update
    char pad1C[0x2C];
    void* p48;                              // 0x48
    char pad50[0x20];
    unsigned int nEntity;                   // 0x70
    char pad74[0xC];
    Vec4_1405D50C0 tVector;                 // 0x80
    Vec4_1405D50C0 tValue;                  // 0x90
    Vec4_1405D50C0 tDefault;                // 0xA0
};
struct Object_1405A7460
{
    char pad00[0x20];
    State_1405A7460* pState;                // 0x20
    void* p28;
    JobPointer_1405A7460 tJob;              // 0x30
};

// 0x00000001405A7460
void sub_00000001405A7460(void* pOwner, Object_1405A7460* pObject, float fTime)
{
    State_1405A7460* pState = pObject->pState;
    if (!pState)
        return;
    if (pState->p48)
    {
        Registry_1405A7460* const pRegistry = static_cast<Registry_1405A7460*>(sub_000000014066B4D0());
        if (sub_00000001405D5800(pRegistry->pEntities, pState->nEntity) || sub_00000001405D4B00(&pRegistry->pEntities, pState->nEntity))
            pState->nDelay = pState->nDelay == 0 ? g_0000000141E7FDD4++ % 16 : pState->nDelay - 1;
        else if (pState->nDelay > 0)
            pState->nDelay = 0;
        const Record_1404F9DF0* const pRecord = sub_00000001404F9DF0(reinterpret_cast<Registry_1404F9DF0*>(&pRegistry->pEntities), pState->nEntity);
        pState->tVector = pRecord->tVector;
        const __m128 vValue = sub_0000000140B519C0(&pRecord->tSource);
        _mm_storeu_ps(&pState->tDefault.x, g_0000000141576F50);
        _mm_storeu_ps(&pState->tValue.x, vValue);
    }
    if (pObject->pState->nDelay == 0)
    {
        Pools* const pPools = sub_0000000140750C80();
        pObject->tJob = Submit(pPools, Lambda_1405A7460{ pOwner, pObject, fTime }, 2);
    }
}
