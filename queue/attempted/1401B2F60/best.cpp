// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void* p, int v, unsigned long long n);
#pragma intrinsic(memset)
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_setzero_ps();
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Callable_1401AE050;
typedef void (*Manager_1401AE050)(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

int sub_00000001401B41A0();   // 0x00000001401B41A0

struct PoolData_1401B2F60;
struct PoolVector_1401B2F60;
void sub_00000001401B27F0(PoolVector_1401B2F60* pVector, unsigned long long nSize);   // 0x00000001401B27F0

void sub_00000001401B5CF0(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);   // 0x00000001401B5CF0
void sub_00000001401B5730();   // 0x00000001401B5730
void sub_00000001401B5750();   // 0x00000001401B5750
extern const void* g_000000014171F718[];   // 0x000000014171F718

// The storage's polymorphic base as this function sees it: deleting destructor in slot 3.
struct Storage_1401B2F60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy(bool bDelete);
};

struct StorageBody_1401B2F60
{
    const void* pVtbl;                      // 0x00
    void* apData[15];                       // 0x08

    StorageBody_1401B2F60()
    {
        memset(&apData[1], 0, 16);
        memset(&apData[4], 0, 16);
        _ReadWriteBarrier();
        for (int i = 0; i < 6; i++)
            apData[i] = nullptr;
        pVtbl = g_000000014171F718;
        for (int i = 6; i < 15; i++)
            apData[i] = nullptr;
    }
};

struct PolyVtable_1401B2F60
{
    void (*pfnFirst)();
    void (*pfnSecond)();

    PolyVtable_1401B2F60(void (*pfnFirstIn)(), void (*pfnSecondIn)())
    {
        _ReadWriteBarrier();
        pfnSecond = pfnSecondIn;
        pfnFirst = pfnFirstIn;
    }
};

struct PoolData_1401B2F60
{
    Callable_1401AE050* Any() { return reinterpret_cast<Callable_1401AE050*>(this); }
    Manager_1401AE050 pfnManager;           // 0x00
    void* pData;                            // 0x08
    void* pExtra;                           // 0x10
    const PolyVtable_1401B2F60* pPolyVtbl;  // 0x18
    Storage_1401B2F60* pPool;               // 0x20
};

struct PoolVector_1401B2F60
{
    PoolData_1401B2F60* pBegin;
    PoolData_1401B2F60* pEnd;
    PoolData_1401B2F60* pCapacity;
};

struct Registry_1401B2F60
{
    PoolVector_1401B2F60 tPools;            // 0x00
};

// EnTT basic_registry::assure<T>(): the pool for the component type, created on first use (its storage allocated
// from the shared allocator and bound into the pool's poly).
// 0x00000001401B2F60
Storage_1401B2F60* sub_00000001401B2F60(Registry_1401B2F60* pThis)
{
    const unsigned long long nIndex = (unsigned int)sub_00000001401B41A0();
    if (!(nIndex < (unsigned long long)(pThis->tPools.pEnd - pThis->tPools.pBegin)))
        sub_00000001401B27F0(&pThis->tPools, nIndex + 1);
    PoolData_1401B2F60& tData = pThis->tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        Storage_1401B2F60* pNew = reinterpret_cast<Storage_1401B2F60*>(new (sub_00000001406DC3E0()->Alloc(0x80, 1)) StorageBody_1401B2F60());
        Storage_1401B2F60* pOld = tData.pPool;
        tData.pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(false);
            pAllocator->Free(pOld);
        }
        struct Temp
        {
            Manager_1401AE050 pfnManager;
            void* pData;
            void* pExtra;
            const PolyVtable_1401B2F60* pPolyVtbl;
        } tTemp;
        tTemp.pData = tData.pPool;
        tTemp.pfnManager = sub_00000001401B5CF0;
        static PolyVtable_1401B2F60 s_tVtbl(&sub_00000001401B5750, &sub_00000001401B5730);
        tTemp.pPolyVtbl = &s_tVtbl;
        sub_00000001401AE050(reinterpret_cast<Callable_1401AE050*>(&tTemp), tData.Any());
        const PolyVtable_1401B2F60* pSwap = tData.pPolyVtbl;
        tData.pPolyVtbl = tTemp.pPolyVtbl;
        tTemp.pPolyVtbl = pSwap;
        tTemp.pfnManager(2, reinterpret_cast<Callable_1401AE050*>(&tTemp), nullptr);
    }
    return pThis->tPools.pBegin[nIndex].pPool;
}
