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

int sub_000000014059BA20();   // 0x000000014059BA20

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_1405CCF30;
void* sub_00000001405CCF30(int nOp, Storage_1405CCF30* pSrc, void* pDst);   // 0x00000001405CCF30
void* sub_00000001405C27C0(void* pThis);   // 0x00000001405C27C0
struct Any_1405C27E0;
void sub_00000001405C27E0(Any_1405C27E0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C27E0

struct Ends_14058D790 { void* pEnd; void* pCapacity; };
struct Vector_14058D790
{
    void* pBegin; Ends_14058D790 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages and the packed entities (the component has no data).
class __declspec(novtable) SparseSet_14058D790
{
public:
    SparseSet_14058D790() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14058D790 tSparse;              // 0x08
    Vector_14058D790 tPacked;              // 0x20
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14058D790 : public SparseSet_14058D790
{
public:
    Pool_14058D790() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x000000014005F410
    void Slot1() override;   // 0x000000014005F410
    void Slot2() override;   // 0x000000014005F410
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B4080

    Vector_14058D790 tFirst;               // 0x38
    Vector_14058D790 tSecond;              // 0x50
    Vector_14058D790 tThird;               // 0x68
};

inline void* Allocate_14058D790(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14058D790)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14058D790
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14058D790(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14058D790
{
    AnyVtable_14058D790 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14058D790* pVtable;  // 0x18

    static const StorageVtable_14058D790* GetVtable()
    {
        static StorageVtable_14058D790 s_tVtable((void*)&sub_00000001405C27E0, (void*)&sub_00000001405C27C0);
        return &s_tVtable;
    }
    explicit PolyStorage_14058D790(Pool_14058D790* pPool)
        : pfnVtable((AnyVtable_14058D790)&sub_00000001405CCF30), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14058D790() { pfnVtable(2, this, nullptr); }
    PolyStorage_14058D790& operator=(PolyStorage_14058D790&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_14058D790* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14058D790
{
    PolyStorage_14058D790 tPoly;           // 0x00
    Pool_14058D790* pPool;                 // 0x20

    void Reset(Pool_14058D790* pNew)
    {
        Pool_14058D790* pOld = pPool;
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
    PoolData_14058D790* pBegin;            // 0x00
    PoolData_14058D790* pEnd;              // 0x08
    PoolData_14058D790* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_14058D790
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14058D790& Assure();
};

// 0x000000014058D790
Pool_14058D790& Registry_14058D790::Assure()
{
    const unsigned int nIndex = sub_000000014059BA20();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_14058D790& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14058D790(sizeof(Pool_14058D790), 1)) Pool_14058D790());
        tData.tPoly = PolyStorage_14058D790(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
