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

int sub_00000001408B54C0();   // 0x00000001408B54C0

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_1408CAC50;
void* sub_00000001408CAC50(int nOp, Storage_1408CAC50* pSrc, void* pDst);   // 0x00000001408CAC50
void* sub_00000001408C7FD0(void* pThis);   // 0x00000001408C7FD0
struct Holder_1408C7FF0;
void sub_00000001408C7FF0(Holder_1408C7FF0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001408C7FF0

struct Ends_1408BA650 { void* pEnd; void* pCapacity; };
struct Vector_1408BA650
{
    void* pBegin; Ends_1408BA650 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1408BA650
{
public:
    SparseSet_1408BA650() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1408BA650 tSparse;              // 0x08
    Vector_1408BA650 tPacked;              // 0x20
    Vector_1408BA650 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1408BA650 : public SparseSet_1408BA650
{
public:
    Pool_1408BA650() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001408B5EE0
    void Slot1() override;   // 0x00000001408B5E10
    void Slot2() override;   // 0x00000001408B5D90
    void* Destroy(unsigned int nFlags) override;   // 0x00000001408C0220

    Vector_1408BA650 tFirst;               // 0x50
    Vector_1408BA650 tSecond;              // 0x68
    Vector_1408BA650 tThird;               // 0x80
};

inline void* Allocate_1408BA650(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_1408BA650)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1408BA650
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_1408BA650(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1408BA650
{
    AnyVtable_1408BA650 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1408BA650* pVtable;  // 0x18

    static const StorageVtable_1408BA650* GetVtable()
    {
        static StorageVtable_1408BA650 s_tVtable((void*)&sub_00000001408C7FF0, (void*)&sub_00000001408C7FD0);
        return &s_tVtable;
    }
    explicit PolyStorage_1408BA650(Pool_1408BA650* pPool)
        : pfnVtable((AnyVtable_1408BA650)&sub_00000001408CAC50), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1408BA650() { pfnVtable(2, this, nullptr); }
    PolyStorage_1408BA650& operator=(PolyStorage_1408BA650&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_1408BA650* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_1408BA650
{
    PolyStorage_1408BA650 tPoly;           // 0x00
    Pool_1408BA650* pPool;                 // 0x20

    void Reset(Pool_1408BA650* pNew)
    {
        Pool_1408BA650* pOld = pPool;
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
    PoolData_1408BA650* pBegin;            // 0x00
    PoolData_1408BA650* pEnd;              // 0x08
    PoolData_1408BA650* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_1408BA650
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1408BA650& Assure();
};

// 0x00000001408BA650
Pool_1408BA650& Registry_1408BA650::Assure()
{
    const unsigned int nIndex = sub_00000001408B54C0();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_1408BA650& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1408BA650(sizeof(Pool_1408BA650), 1)) Pool_1408BA650());
        tData.tPoly = PolyStorage_1408BA650(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
