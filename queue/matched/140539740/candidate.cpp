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

int sub_000000014054B520();   // 0x000000014054B520

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1405656C0;
void* sub_00000001405656C0(int nOp, Storage_1405656C0* pSrc, void* pDst);   // 0x00000001405656C0
void* sub_000000014055B630(void* pThis);   // 0x000000014055B630
struct Holder_14055B650;
void sub_000000014055B650(Holder_14055B650* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014055B650

struct Ends_140539740 { void* pEnd; void* pCapacity; };
struct Vector_140539740
{
    void* pBegin; Ends_140539740 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140539740
{
public:
    SparseSet_140539740() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140539740 tSparse;              // 0x08
    Vector_140539740 tPacked;              // 0x20
    Vector_140539740 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140539740 : public SparseSet_140539740
{
public:
    Pool_140539740() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001405308D0
    void Slot1() override;   // 0x0000000140530790
    void Slot2() override;   // 0x0000000140530760
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140549CB0

    Vector_140539740 tFirst;               // 0x50
    Vector_140539740 tSecond;              // 0x68
    Vector_140539740 tThird;               // 0x80
};

inline void* Allocate_140539740(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140539740)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140539740
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140539740(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140539740
{
    AnyVtable_140539740 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140539740* pVtable;  // 0x18

    static const StorageVtable_140539740* GetVtable()
    {
        static StorageVtable_140539740 s_tVtable((void*)&sub_000000014055B650, (void*)&sub_000000014055B630);
        return &s_tVtable;
    }
    explicit PolyStorage_140539740(Pool_140539740* pPool)
        : pfnVtable((AnyVtable_140539740)&sub_00000001405656C0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140539740() { pfnVtable(2, this, nullptr); }
    PolyStorage_140539740& operator=(PolyStorage_140539740&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_140539740* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140539740
{
    PolyStorage_140539740 tPoly;           // 0x00
    Pool_140539740* pPool;                 // 0x20

    void Reset(Pool_140539740* pNew)
    {
        Pool_140539740* pOld = pPool;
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
    PoolData_140539740* pBegin;            // 0x00
    PoolData_140539740* pEnd;              // 0x08
    PoolData_140539740* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_140539740
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_140539740& Assure();
};

// 0x0000000140539740
Pool_140539740& Registry_140539740::Assure()
{
    const unsigned int nIndex = sub_000000014054B520();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_140539740& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140539740(sizeof(Pool_140539740), 1)) Pool_140539740());
        tData.tPoly = PolyStorage_140539740(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
