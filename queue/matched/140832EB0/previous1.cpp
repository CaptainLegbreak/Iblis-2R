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

int sub_000000014053D440();   // 0x000000014053D440

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_14083BD80;
void* sub_000000014083BD80(int nOp, Storage_14083BD80* pSrc, void* pDst);   // 0x000000014083BD80
void* sub_000000014083A560(void* pThis);   // 0x000000014083A560
struct Any_14083A580;
void sub_000000014083A580(Any_14083A580* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014083A580

struct Ends_140832EB0 { void* pEnd; void* pCapacity; };
struct Vector_140832EB0
{
    void* pBegin; Ends_140832EB0 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140832EB0
{
public:
    SparseSet_140832EB0() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140832EB0 tSparse;              // 0x08
    Vector_140832EB0 tPacked;              // 0x20
    Vector_140832EB0 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140832EB0 : public SparseSet_140832EB0
{
public:
    Pool_140832EB0() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140574BA0
    void Slot1() override;   // 0x0000000140574B80
    void Slot2() override;   // 0x00000001401B2250
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B3F00

    Vector_140832EB0 tFirst;               // 0x50
    Vector_140832EB0 tSecond;              // 0x68
    Vector_140832EB0 tThird;               // 0x80
};

inline void* Allocate_140832EB0(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140832EB0)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140832EB0
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140832EB0(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140832EB0
{
    AnyVtable_140832EB0 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140832EB0* pVtable;  // 0x18

    static const StorageVtable_140832EB0* GetVtable()
    {
        static StorageVtable_140832EB0 s_tVtable((void*)&sub_000000014083A580, (void*)&sub_000000014083A560);
        return &s_tVtable;
    }
    explicit PolyStorage_140832EB0(Pool_140832EB0* pPool)
        : pfnVtable((AnyVtable_140832EB0)&sub_000000014083BD80), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140832EB0() { pfnVtable(2, this, nullptr); }
    PolyStorage_140832EB0& operator=(PolyStorage_140832EB0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_140832EB0* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140832EB0
{
    PolyStorage_140832EB0 tPoly;           // 0x00
    Pool_140832EB0* pPool;                 // 0x20

    void Reset(Pool_140832EB0* pNew)
    {
        Pool_140832EB0* pOld = pPool;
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
    PoolData_140832EB0* pBegin;            // 0x00
    PoolData_140832EB0* pEnd;              // 0x08
    PoolData_140832EB0* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_140832EB0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_140832EB0& Assure();
};

// 0x0000000140832EB0
Pool_140832EB0& Registry_140832EB0::Assure()
{
    const unsigned int nIndex = sub_000000014053D440();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_140832EB0& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140832EB0(sizeof(Pool_140832EB0), 1)) Pool_140832EB0());
        tData.tPoly = PolyStorage_140832EB0(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
