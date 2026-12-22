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

int sub_000000014053D680();   // 0x000000014053D680

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_140540630;
void* sub_0000000140540630(int nOp, Storage_140540630* pSrc, void* pDst);   // 0x0000000140540630
void* sub_000000014053F530(void* pThis);   // 0x000000014053F530
struct Any_14053F550;
void sub_000000014053F550(Any_14053F550* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014053F550

struct Ends_14053A700 { void* pEnd; void* pCapacity; };
struct Vector_14053A700
{
    void* pBegin; Ends_14053A700 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_14053A700
{
public:
    SparseSet_14053A700() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14053A700 tSparse;              // 0x08
    Vector_14053A700 tPacked;              // 0x20
    Vector_14053A700 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14053A700 : public SparseSet_14053A700
{
public:
    Pool_14053A700() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140538EE0
    void Slot1() override;   // 0x0000000140538EB0
    void Slot2() override;   // 0x00000001401B2250
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B3F00

    Vector_14053A700 tFirst;               // 0x50
    Vector_14053A700 tSecond;              // 0x68
    Vector_14053A700 tThird;               // 0x80
};

inline void* Allocate_14053A700(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14053A700)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14053A700
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14053A700(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14053A700
{
    AnyVtable_14053A700 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14053A700* pVtable;  // 0x18

    static const StorageVtable_14053A700* GetVtable()
    {
        static StorageVtable_14053A700 s_tVtable((void*)&sub_000000014053F550, (void*)&sub_000000014053F530);
        return &s_tVtable;
    }
    explicit PolyStorage_14053A700(Pool_14053A700* pPool)
        : pfnVtable((AnyVtable_14053A700)&sub_0000000140540630), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14053A700() { pfnVtable(2, this, nullptr); }
    PolyStorage_14053A700& operator=(PolyStorage_14053A700&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_14053A700* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14053A700
{
    PolyStorage_14053A700 tPoly;           // 0x00
    Pool_14053A700* pPool;                 // 0x20

    void Reset(Pool_14053A700* pNew)
    {
        Pool_14053A700* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_14053A700
{
    PoolData_14053A700* pBegin;            // 0x00
    PoolData_14053A700* pEnd;              // 0x08
    PoolData_14053A700* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_14053A700* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_14053A700
{
    PoolVector_14053A700 tPools;           // 0x00

    Pool_14053A700& Assure();
};

// 0x000000014053A700
Pool_14053A700& Registry_14053A700::Assure()
{
    const unsigned int nIndex = sub_000000014053D680();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_14053A700& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14053A700(sizeof(Pool_14053A700), 1)) Pool_14053A700());
        tData.tPoly = PolyStorage_14053A700(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
