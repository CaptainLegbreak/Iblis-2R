// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
#include <new>
#include <cstring>
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Registry_14066C7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

int sub_000000014054B580();   // 0x000000014054B580

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1405655E0;
void* sub_00000001405655E0(int nOp, Storage_1405655E0* pSrc, void* pDst);   // 0x00000001405655E0
void* sub_000000014055B530(void* pThis);   // 0x000000014055B530
struct Holder_14055B550;
void sub_000000014055B550(Holder_14055B550* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014055B550

struct Ends_140539530 { void* pEnd; void* pCapacity; };
struct Vector_140539530
{
    void* pBegin; Ends_140539530 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140539530
{
public:
    SparseSet_140539530() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140539530 tSparse;              // 0x08
    Vector_140539530 tPacked;              // 0x20
    Vector_140539530 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140539530 : public SparseSet_140539530
{
public:
    Pool_140539530() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140530BC0
    void Slot1() override;   // 0x0000000140530AA0
    void Slot2() override;   // 0x0000000140530A40
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140549B80

    Vector_140539530 tFirst;               // 0x50
    Vector_140539530 tSecond;              // 0x68
    Vector_140539530 tThird;               // 0x80
};

inline void* Allocate_140539530(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140539530)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140539530
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140539530(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140539530
{
    AnyVtable_140539530 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140539530* pVtable;  // 0x18

    static const StorageVtable_140539530* GetVtable()
    {
        static StorageVtable_140539530 s_tVtable((void*)&sub_000000014055B550, (void*)&sub_000000014055B530);
        return &s_tVtable;
    }
    explicit PolyStorage_140539530(Pool_140539530* pPool)
        : pfnVtable((AnyVtable_140539530)&sub_00000001405655E0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140539530() { pfnVtable(2, this, nullptr); }
    PolyStorage_140539530& operator=(PolyStorage_140539530&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_140539530* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140539530
{
    PolyStorage_140539530 tPoly;           // 0x00
    Pool_140539530* pPool;                 // 0x20

    void Reset(Pool_140539530* pNew)
    {
        Pool_140539530* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct Vector_140174EA0
{
    PoolData_140539530* pBegin;            // 0x00
    PoolData_140539530* pEnd;              // 0x08
    PoolData_140539530* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_140539530
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_140539530& Assure();
};

// 0x0000000140539530
Pool_140539530& Registry_140539530::Assure()
{
    const unsigned int nIndex = sub_000000014054B580();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_140539530& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140539530(sizeof(Pool_140539530), 1)) Pool_140539530());
        tData.tPoly = PolyStorage_140539530(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
