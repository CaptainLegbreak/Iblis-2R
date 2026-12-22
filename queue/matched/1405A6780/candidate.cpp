// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
#include <new>
#include <cstring>
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct AllocatorVtbl_14053D7B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_14053D7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

int sub_00000001405BA410();   // 0x00000001405BA410

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_1405D37F0;
void* sub_00000001405D37F0(int nOp, Storage_1405D37F0* pSrc, void* pDst);   // 0x00000001405D37F0
void* sub_00000001405C9550(void* pThis);   // 0x00000001405C9550
struct Any_1401B5120;
void sub_00000001405C9570(Any_1401B5120* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C9570

struct Ends_1405A6780 { void* pEnd; void* pCapacity; };
struct Vector_1405A6780
{
    void* pBegin; Ends_1405A6780 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1405A6780
{
public:
    SparseSet_1405A6780() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1405A6780 tSparse;              // 0x08
    Vector_1405A6780 tPacked;              // 0x20
    Vector_1405A6780 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1405A6780 : public SparseSet_1405A6780
{
public:
    Pool_1405A6780() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x000000014059A5C0
    void Slot1() override;   // 0x000000014059A490
    void Slot2() override;   // 0x00000001401B2250
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B3F00

    Vector_1405A6780 tFirst;               // 0x50
    Vector_1405A6780 tSecond;              // 0x68
    Vector_1405A6780 tThird;               // 0x80
};

inline void* Allocate_1405A6780(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_1405A6780)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1405A6780
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_1405A6780(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1405A6780
{
    AnyVtable_1405A6780 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1405A6780* pVtable;  // 0x18

    static const StorageVtable_1405A6780* GetVtable()
    {
        static StorageVtable_1405A6780 s_tVtable((void*)&sub_00000001405C9570, (void*)&sub_00000001405C9550);
        return &s_tVtable;
    }
    explicit PolyStorage_1405A6780(Pool_1405A6780* pPool)
        : pfnVtable((AnyVtable_1405A6780)&sub_00000001405D37F0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1405A6780() { pfnVtable(2, this, nullptr); }
    PolyStorage_1405A6780& operator=(PolyStorage_1405A6780&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_1405A6780* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_1405A6780
{
    PolyStorage_1405A6780 tPoly;           // 0x00
    Pool_1405A6780* pPool;                 // 0x20

    void Reset(Pool_1405A6780* pNew)
    {
        Pool_1405A6780* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_1401B15C0
{
    PoolData_1405A6780* pBegin;            // 0x00
    PoolData_1405A6780* pEnd;              // 0x08
    PoolData_1405A6780* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_1405A6780
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1405A6780& Assure();
};

// 0x00000001405A6780
Pool_1405A6780& Registry_1405A6780::Assure()
{
    const unsigned int nIndex = sub_00000001405BA410();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_1405A6780& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1405A6780(sizeof(Pool_1405A6780), 1)) Pool_1405A6780());
        tData.tPoly = PolyStorage_1405A6780(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
