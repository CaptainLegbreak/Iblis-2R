// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
// iblis: std:c++17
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
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

extern int g_0000000141E7D6F4; // 0x0000000141E7D6F4

// entt::type_seq<Component>::value(): the first call takes the next number from the shared counter.
inline unsigned int TypeIndex_1405219A0()
{
    static const int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond); // 0x0000000140170700

struct Storage_1404D1460;
struct Storage_14055F600;
void* sub_000000014055F600(int nOp, Storage_14055F600* pSrc, void* pDst);   // 0x000000014055F600
void* sub_0000000140554F00(void* pThis);                                  // 0x0000000140554F00
struct Any_1401777D0;
struct Any_140554F20;
void sub_0000000140554F20(Any_140554F20* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140554F20
// iblis: differs this unit's own view of the types; same registers and sizes

struct Ends_1405219A0
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_1405219A0
{
    void* pBegin;
    Ends_1405219A0 tEnds;
    void ZeroV()
    {
        pBegin = nullptr;
        tEnds.pEnd = nullptr;
        *(void* volatile*)&tEnds.pCapacity = nullptr;
    }
    void Zero()
    {
        pBegin = nullptr;
        tEnds.pEnd = nullptr;
        tEnds.pCapacity = nullptr;
    }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1405219A0
{
  public:
    SparseSet_1405219A0()
    {
        memset(&tSparse.tEnds, 0, 16);
        memset(&tPacked.tEnds, 0, 16);
        memset(&tDense.tEnds, 0, 16);
        tSparse.ZeroV();
        tPacked.ZeroV();
        tDense.ZeroV();
    }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1405219A0 tSparse; // 0x08
    Vector_1405219A0 tPacked; // 0x20
    Vector_1405219A0 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1405219A0 : public SparseSet_1405219A0
{
  public:
    Pool_1405219A0()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x0000000140507B40
    void Slot1() override;                       // 0x0000000140507B10
    void Slot2() override;                       // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override; // 0x00000001401765B0

    Vector_1405219A0 tFirst;  // 0x50
    Vector_1405219A0 tSecond; // 0x68
    Vector_1405219A0 tThird;  // 0x80
};

inline void* Allocate_1405219A0(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_1405219A0)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1405219A0
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_1405219A0(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1405219A0
{
    AnyVtable_1405219A0 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1405219A0* pVtable; // 0x18

    static const StorageVtable_1405219A0* GetVtable()
    {
        static StorageVtable_1405219A0 s_tVtable((void*)&sub_0000000140554F20, (void*)&sub_0000000140554F00);
        return &s_tVtable;
    }
    explicit PolyStorage_1405219A0(Pool_1405219A0* pPool)
        : pfnVtable((AnyVtable_1405219A0)&sub_000000014055F600), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1405219A0()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_1405219A0&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_1405219A0* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_1405219A0
{
    PolyStorage_1405219A0 tPoly; // 0x00
    Pool_1405219A0* pPool;       // 0x20

    void Reset(Pool_1405219A0* pNew)
    {
        Pool_1405219A0* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_1405219A0
{
    PoolData_1405219A0* pBegin;    // 0x00
    PoolData_1405219A0* pEnd;      // 0x08
    PoolData_1405219A0* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_140174EA0;
void sub_0000000140174EA0(Vector_140174EA0* pVector, unsigned long long nSize);   // 0x0000000140174EA0

struct Registry_1405219A0
{
    PoolVector_1405219A0 tPools; // 0x00

    Pool_1405219A0& Assure();
};

// 0x00000001405219A0
Pool_1405219A0& Registry_1405219A0::Assure()
{
    const unsigned int nIndex = TypeIndex_1405219A0();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0((Vector_140174EA0*)&tPools, nIndex + 1ull);
    PoolData_1405219A0& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1405219A0(sizeof(Pool_1405219A0), 1)) Pool_1405219A0());
        tData.tPoly = PolyStorage_1405219A0(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
