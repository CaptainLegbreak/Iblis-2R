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

int sub_000000014059AC70();   // 0x000000014059AC70

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_1405CE990;
void* sub_00000001405CE990(int nOp, Storage_1405CE990* pSrc, void* pDst);   // 0x00000001405CE990
void* sub_00000001405C4560(void* pThis);   // 0x00000001405C4560
struct Any;
void sub_00000001405C4580(Any* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C4580

struct Ends_140592570 { void* pEnd; void* pCapacity; };
struct Vector_140592570
{
    void* pBegin; Ends_140592570 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140592570
{
public:
    SparseSet_140592570() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140592570 tSparse;              // 0x08
    Vector_140592570 tPacked;              // 0x20
    Vector_140592570 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140592570 : public SparseSet_140592570
{
public:
    Pool_140592570() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140575D60
    void Slot1() override;   // 0x0000000140575CA0
    void Slot2() override;   // 0x0000000140575C40
    void* Destroy(unsigned int nFlags) override;   // 0x00000001405992A0

    Vector_140592570 tFirst;               // 0x50
    Vector_140592570 tSecond;              // 0x68
    Vector_140592570 tThird;               // 0x80
};

inline void* Allocate_140592570(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140592570)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140592570
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140592570(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140592570
{
    AnyVtable_140592570 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140592570* pVtable;  // 0x18

    static const StorageVtable_140592570* GetVtable()
    {
        static StorageVtable_140592570 s_tVtable((void*)&sub_00000001405C4580, (void*)&sub_00000001405C4560);
        return &s_tVtable;
    }
    explicit PolyStorage_140592570(Pool_140592570* pPool)
        : pfnVtable((AnyVtable_140592570)&sub_00000001405CE990), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140592570() { pfnVtable(2, this, nullptr); }
    PolyStorage_140592570& operator=(PolyStorage_140592570&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_140592570* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140592570
{
    PolyStorage_140592570 tPoly;           // 0x00
    Pool_140592570* pPool;                 // 0x20

    void Reset(Pool_140592570* pNew)
    {
        Pool_140592570* pOld = pPool;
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
    PoolData_140592570* pBegin;            // 0x00
    PoolData_140592570* pEnd;              // 0x08
    PoolData_140592570* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_140592570
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_140592570& Assure();
};

// 0x0000000140592570
Pool_140592570& Registry_140592570::Assure()
{
    const unsigned int nIndex = sub_000000014059AC70();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_140592570& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140592570(sizeof(Pool_140592570), 1)) Pool_140592570());
        tData.tPoly = PolyStorage_140592570(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
