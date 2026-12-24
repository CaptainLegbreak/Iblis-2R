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

int sub_00000001405C8AC0();   // 0x00000001405C8AC0

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1405D0250;
void* sub_00000001405D0250(int nOp, Storage_1405D0250* pSrc, void* pDst);   // 0x00000001405D0250
void* sub_00000001405CEB70(void* pThis);   // 0x00000001405CEB70
struct Holder_1405CEB90;
void sub_00000001405CEB90(Holder_1405CEB90* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405CEB90

struct Ends_1405CA990 { void* pEnd; void* pCapacity; };
struct Vector_1405CA990
{
    void* pBegin; Ends_1405CA990 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1405CA990
{
public:
    SparseSet_1405CA990() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1405CA990 tSparse;              // 0x08
    Vector_1405CA990 tPacked;              // 0x20
    Vector_1405CA990 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1405CA990 : public SparseSet_1405CA990
{
public:
    Pool_1405CA990() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001405C9200
    void Slot1() override;   // 0x00000001405C91B0
    void Slot2() override;   // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401765B0

    Vector_1405CA990 tFirst;               // 0x50
    Vector_1405CA990 tSecond;              // 0x68
    Vector_1405CA990 tThird;               // 0x80
};

inline void* Allocate_1405CA990(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_1405CA990)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1405CA990
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_1405CA990(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1405CA990
{
    AnyVtable_1405CA990 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1405CA990* pVtable;  // 0x18

    static const StorageVtable_1405CA990* GetVtable()
    {
        static StorageVtable_1405CA990 s_tVtable((void*)&sub_00000001405CEB90, (void*)&sub_00000001405CEB70);
        return &s_tVtable;
    }
    explicit PolyStorage_1405CA990(Pool_1405CA990* pPool)
        : pfnVtable((AnyVtable_1405CA990)&sub_00000001405D0250), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1405CA990() { pfnVtable(2, this, nullptr); }
    PolyStorage_1405CA990& operator=(PolyStorage_1405CA990&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_1405CA990* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_1405CA990
{
    PolyStorage_1405CA990 tPoly;           // 0x00
    Pool_1405CA990* pPool;                 // 0x20

    void Reset(Pool_1405CA990* pNew)
    {
        Pool_1405CA990* pOld = pPool;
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
    PoolData_1405CA990* pBegin;            // 0x00
    PoolData_1405CA990* pEnd;              // 0x08
    PoolData_1405CA990* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_1405CA990
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_1405CA990& Assure();
};

// 0x00000001405CA990
Pool_1405CA990& Registry_1405CA990::Assure()
{
    const unsigned int nIndex = sub_00000001405C8AC0();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_1405CA990& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1405CA990(sizeof(Pool_1405CA990), 1)) Pool_1405CA990());
        tData.tPoly = PolyStorage_1405CA990(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
