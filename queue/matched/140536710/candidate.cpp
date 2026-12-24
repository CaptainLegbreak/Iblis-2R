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
inline unsigned int TypeIndex_140536710()
{
    static const int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond); // 0x0000000140170700

struct Storage_1404D1460;
struct Storage_1405642A0;
void* sub_00000001405642A0(int nOp, Storage_1405642A0* pSrc, void* pDst);   // 0x00000001405642A0
void* sub_0000000140559E00(void* pThis);                                  // 0x0000000140559E00
struct Any_1401777D0;
struct Any_140559E20;
void sub_0000000140559E20(Any_140559E20* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140559E20
// iblis: differs this unit's own view of the types; same registers and sizes

struct Ends_140536710
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_140536710
{
    void* pBegin;
    Ends_140536710 tEnds;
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
class __declspec(novtable) SparseSet_140536710
{
  public:
    SparseSet_140536710()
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

    Vector_140536710 tSparse; // 0x08
    Vector_140536710 tPacked; // 0x20
    Vector_140536710 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140536710 : public SparseSet_140536710
{
  public:
    Pool_140536710()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x0000000140532450
    void Slot1() override;                       // 0x0000000140532380
    void Slot2() override;                       // 0x0000000140532320
    void* Destroy(unsigned int nFlags) override; // 0x0000000140548CF0

    Vector_140536710 tFirst;  // 0x50
    Vector_140536710 tSecond; // 0x68
    Vector_140536710 tThird;  // 0x80
};

inline void* Allocate_140536710(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_140536710)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140536710
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_140536710(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140536710
{
    AnyVtable_140536710 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140536710* pVtable; // 0x18

    static const StorageVtable_140536710* GetVtable()
    {
        static StorageVtable_140536710 s_tVtable((void*)&sub_0000000140559E20, (void*)&sub_0000000140559E00);
        return &s_tVtable;
    }
    explicit PolyStorage_140536710(Pool_140536710* pPool)
        : pfnVtable((AnyVtable_140536710)&sub_00000001405642A0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140536710()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_140536710&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_140536710* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_140536710
{
    PolyStorage_140536710 tPoly; // 0x00
    Pool_140536710* pPool;       // 0x20

    void Reset(Pool_140536710* pNew)
    {
        Pool_140536710* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_140536710
{
    PoolData_140536710* pBegin;    // 0x00
    PoolData_140536710* pEnd;      // 0x08
    PoolData_140536710* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_140174EA0;
void sub_0000000140174EA0(Vector_140174EA0* pVector, unsigned long long nSize);   // 0x0000000140174EA0

struct Registry_140536710
{
    PoolVector_140536710 tPools; // 0x00

    Pool_140536710& Assure();
};

// 0x0000000140536710
Pool_140536710& Registry_140536710::Assure()
{
    const unsigned int nIndex = TypeIndex_140536710();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0((Vector_140174EA0*)&tPools, nIndex + 1ull);
    PoolData_140536710& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140536710(sizeof(Pool_140536710), 1)) Pool_140536710());
        tData.tPoly = PolyStorage_140536710(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
