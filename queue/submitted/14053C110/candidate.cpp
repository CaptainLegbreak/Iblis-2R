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

int sub_000000014053D3E0();   // 0x000000014053D3E0

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_140540E00;
void* sub_0000000140540E00(int nOp, Storage_140540E00* pSrc, void* pDst);   // 0x0000000140540E00
void* sub_000000014053FF30(void* pThis);   // 0x000000014053FF30
struct Any_14053FF50;
void sub_000000014053FF50(Any_14053FF50* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014053FF50

struct Ends_14053C110 { void* pEnd; void* pCapacity; };
struct Vector_14053C110
{
    void* pBegin; Ends_14053C110 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages and the packed entities (the component has no data).
class __declspec(novtable) SparseSet_14053C110
{
public:
    SparseSet_14053C110() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14053C110 tSparse;              // 0x08
    Vector_14053C110 tPacked;              // 0x20
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14053C110 : public SparseSet_14053C110
{
public:
    Pool_14053C110() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x000000014005F410
    void Slot1() override;   // 0x000000014005F410
    void Slot2() override;   // 0x000000014005F410
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B4080

    Vector_14053C110 tFirst;               // 0x38
    Vector_14053C110 tSecond;              // 0x50
    Vector_14053C110 tThird;               // 0x68
};

inline void* Allocate_14053C110(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14053C110)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14053C110
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14053C110(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14053C110
{
    AnyVtable_14053C110 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14053C110* pVtable;  // 0x18

    static const StorageVtable_14053C110* GetVtable()
    {
        static StorageVtable_14053C110 s_tVtable((void*)&sub_000000014053FF50, (void*)&sub_000000014053FF30);
        return &s_tVtable;
    }
    explicit PolyStorage_14053C110(Pool_14053C110* pPool)
        : pfnVtable((AnyVtable_14053C110)&sub_0000000140540E00), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14053C110() { pfnVtable(2, this, nullptr); }
    PolyStorage_14053C110& operator=(PolyStorage_14053C110&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_14053C110* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14053C110
{
    PolyStorage_14053C110 tPoly;           // 0x00
    Pool_14053C110* pPool;                 // 0x20

    void Reset(Pool_14053C110* pNew)
    {
        Pool_14053C110* pOld = pPool;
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
    PoolData_14053C110* pBegin;            // 0x00
    PoolData_14053C110* pEnd;              // 0x08
    PoolData_14053C110* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_14053C110
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14053C110& Assure();
};

// 0x000000014053C110
Pool_14053C110& Registry_14053C110::Assure()
{
    const unsigned int nIndex = sub_000000014053D3E0();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_14053C110& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14053C110(sizeof(Pool_14053C110), 1)) Pool_14053C110());
        tData.tPoly = PolyStorage_14053C110(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
