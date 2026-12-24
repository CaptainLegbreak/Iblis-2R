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

int sub_00000001407C3FE0();   // 0x00000001407C3FE0

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1407CACA0;
void* sub_00000001407CACA0(int nOp, Storage_1407CACA0* pSrc, void* pDst);   // 0x00000001407CACA0
void* sub_00000001407C9450(void* pThis);   // 0x00000001407C9450
struct Any_1407C9470;
void sub_00000001407C9470(Any_1407C9470* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001407C9470

struct Ends_1407C2F60 { void* pEnd; void* pCapacity; };
struct Vector_1407C2F60
{
    void* pBegin; Ends_1407C2F60 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1407C2F60
{
public:
    SparseSet_1407C2F60() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1407C2F60 tSparse;              // 0x08
    Vector_1407C2F60 tPacked;              // 0x20
    Vector_1407C2F60 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1407C2F60 : public SparseSet_1407C2F60
{
public:
    Pool_1407C2F60() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001407BB690
    void Slot1() override;   // 0x00000001407BB5B0
    void Slot2() override;   // 0x00000001407BB580
    void* Destroy(unsigned int nFlags) override;   // 0x00000001407C3D30

    Vector_1407C2F60 tFirst;               // 0x50
    Vector_1407C2F60 tSecond;              // 0x68
    Vector_1407C2F60 tThird;               // 0x80
};

inline void* Allocate_1407C2F60(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_1407C2F60)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1407C2F60
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_1407C2F60(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1407C2F60
{
    AnyVtable_1407C2F60 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1407C2F60* pVtable;  // 0x18

    static const StorageVtable_1407C2F60* GetVtable()
    {
        static StorageVtable_1407C2F60 s_tVtable((void*)&sub_00000001407C9470, (void*)&sub_00000001407C9450);
        return &s_tVtable;
    }
    explicit PolyStorage_1407C2F60(Pool_1407C2F60* pPool)
        : pfnVtable((AnyVtable_1407C2F60)&sub_00000001407CACA0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1407C2F60() { pfnVtable(2, this, nullptr); }
    PolyStorage_1407C2F60& operator=(PolyStorage_1407C2F60&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_1407C2F60* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_1407C2F60
{
    PolyStorage_1407C2F60 tPoly;           // 0x00
    Pool_1407C2F60* pPool;                 // 0x20

    void Reset(Pool_1407C2F60* pNew)
    {
        Pool_1407C2F60* pOld = pPool;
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
    PoolData_1407C2F60* pBegin;            // 0x00
    PoolData_1407C2F60* pEnd;              // 0x08
    PoolData_1407C2F60* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_1407C2F60
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_1407C2F60& Assure();
};

// 0x00000001407C2F60
Pool_1407C2F60& Registry_1407C2F60::Assure()
{
    const unsigned int nIndex = sub_00000001407C3FE0();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_1407C2F60& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1407C2F60(sizeof(Pool_1407C2F60), 1)) Pool_1407C2F60());
        tData.tPoly = PolyStorage_1407C2F60(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
