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

int sub_0000000140685E10();   // 0x0000000140685E10

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1406A14D0;
void* sub_00000001406A14D0(int nOp, Storage_1406A14D0* pSrc, void* pDst);   // 0x00000001406A14D0
void* sub_00000001406A1080(void* pThis);   // 0x00000001406A1080
struct Any;
void sub_00000001406A10A0(Any* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001406A10A0

struct Ends_14069F770 { void* pEnd; void* pCapacity; };
struct Vector_14069F770
{
    void* pBegin; Ends_14069F770 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_14069F770
{
public:
    SparseSet_14069F770() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14069F770 tSparse;              // 0x08
    Vector_14069F770 tPacked;              // 0x20
    Vector_14069F770 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14069F770 : public SparseSet_14069F770
{
public:
    Pool_14069F770() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x000000014069F0B0
    void Slot1() override;   // 0x000000014069EF80
    void Slot2() override;   // 0x000000014069EF50
    void* Destroy(unsigned int nFlags) override;   // 0x000000014069FEC0

    Vector_14069F770 tFirst;               // 0x50
    Vector_14069F770 tSecond;              // 0x68
    Vector_14069F770 tThird;               // 0x80
};

inline void* Allocate_14069F770(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14069F770)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14069F770
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14069F770(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14069F770
{
    AnyVtable_14069F770 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14069F770* pVtable;  // 0x18

    static const StorageVtable_14069F770* GetVtable()
    {
        static StorageVtable_14069F770 s_tVtable((void*)&sub_00000001406A10A0, (void*)&sub_00000001406A1080);
        return &s_tVtable;
    }
    explicit PolyStorage_14069F770(Pool_14069F770* pPool)
        : pfnVtable((AnyVtable_14069F770)&sub_00000001406A14D0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14069F770() { pfnVtable(2, this, nullptr); }
    PolyStorage_14069F770& operator=(PolyStorage_14069F770&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_14069F770* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14069F770
{
    PolyStorage_14069F770 tPoly;           // 0x00
    Pool_14069F770* pPool;                 // 0x20

    void Reset(Pool_14069F770* pNew)
    {
        Pool_14069F770* pOld = pPool;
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
    PoolData_14069F770* pBegin;            // 0x00
    PoolData_14069F770* pEnd;              // 0x08
    PoolData_14069F770* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_14069F770
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_14069F770& Assure();
};

// 0x000000014069F770
Pool_14069F770& Registry_14069F770::Assure()
{
    const unsigned int nIndex = sub_0000000140685E10();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_14069F770& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14069F770(sizeof(Pool_14069F770), 1)) Pool_14069F770());
        tData.tPoly = PolyStorage_14069F770(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
