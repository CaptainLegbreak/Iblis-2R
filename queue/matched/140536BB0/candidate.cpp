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

int sub_0000000140538C20();   // 0x0000000140538C20

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_14053FFE0;
void* sub_000000014053FFE0(int nOp, Storage_14053FFE0* pSrc, void* pDst);   // 0x000000014053FFE0
void* sub_000000014053EED0(void* pThis);   // 0x000000014053EED0
struct Any_14053EEF0;
void sub_000000014053EEF0(Any_14053EEF0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014053EEF0

struct Ends_140536BB0 { void* pEnd; void* pCapacity; };
struct Vector_140536BB0
{
    void* pBegin; Ends_140536BB0 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages and the packed entities (the component has no data).
class __declspec(novtable) SparseSet_140536BB0
{
public:
    SparseSet_140536BB0() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140536BB0 tSparse;              // 0x08
    Vector_140536BB0 tPacked;              // 0x20
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140536BB0 : public SparseSet_140536BB0
{
public:
    Pool_140536BB0() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x000000014005F410
    void Slot1() override;   // 0x000000014005F410
    void Slot2() override;   // 0x000000014005F410
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B4080

    Vector_140536BB0 tFirst;               // 0x38
    Vector_140536BB0 tSecond;              // 0x50
    Vector_140536BB0 tThird;               // 0x68
};

inline void* Allocate_140536BB0(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140536BB0)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140536BB0
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140536BB0(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140536BB0
{
    AnyVtable_140536BB0 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140536BB0* pVtable;  // 0x18

    static const StorageVtable_140536BB0* GetVtable()
    {
        static StorageVtable_140536BB0 s_tVtable((void*)&sub_000000014053EEF0, (void*)&sub_000000014053EED0);
        return &s_tVtable;
    }
    explicit PolyStorage_140536BB0(Pool_140536BB0* pPool)
        : pfnVtable((AnyVtable_140536BB0)&sub_000000014053FFE0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140536BB0() { pfnVtable(2, this, nullptr); }
    PolyStorage_140536BB0& operator=(PolyStorage_140536BB0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_140536BB0* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140536BB0
{
    PolyStorage_140536BB0 tPoly;           // 0x00
    Pool_140536BB0* pPool;                 // 0x20

    void Reset(Pool_140536BB0* pNew)
    {
        Pool_140536BB0* pOld = pPool;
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
    PoolData_140536BB0* pBegin;            // 0x00
    PoolData_140536BB0* pEnd;              // 0x08
    PoolData_140536BB0* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_140536BB0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_140536BB0& Assure();
};

// 0x0000000140536BB0
Pool_140536BB0& Registry_140536BB0::Assure()
{
    const unsigned int nIndex = sub_0000000140538C20();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_140536BB0& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140536BB0(sizeof(Pool_140536BB0), 1)) Pool_140536BB0());
        tData.tPoly = PolyStorage_140536BB0(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
