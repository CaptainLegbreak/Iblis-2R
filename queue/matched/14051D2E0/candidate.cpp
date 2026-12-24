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
inline unsigned int TypeIndex_14051D2E0()
{
    static const int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond); // 0x0000000140170700

struct Storage_1404D1460;
struct Storage_14055DAC0;
void* sub_000000014055DAC0(int nOp, Storage_14055DAC0* pSrc, void* pDst);   // 0x000000014055DAC0
void* sub_0000000140553140(void* pThis);                                  // 0x0000000140553140
struct Any_1401777D0;
struct Any_140553160;
void sub_0000000140553160(Any_140553160* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140553160

struct Ends_14051D2E0
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_14051D2E0
{
    void* pBegin;
    Ends_14051D2E0 tEnds;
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
class __declspec(novtable) SparseSet_14051D2E0
{
  public:
    SparseSet_14051D2E0()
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

    Vector_14051D2E0 tSparse; // 0x08
    Vector_14051D2E0 tPacked; // 0x20
    Vector_14051D2E0 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14051D2E0 : public SparseSet_14051D2E0
{
  public:
    Pool_14051D2E0()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x00000001404CA170
    void Slot1() override;                       // 0x00000001404CA150
    void Slot2() override;                       // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override; // 0x00000001401765B0

    Vector_14051D2E0 tFirst;  // 0x50
    Vector_14051D2E0 tSecond; // 0x68
    Vector_14051D2E0 tThird;  // 0x80
};

inline void* Allocate_14051D2E0(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_14051D2E0)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14051D2E0
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_14051D2E0(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14051D2E0
{
    AnyVtable_14051D2E0 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14051D2E0* pVtable; // 0x18

    static const StorageVtable_14051D2E0* GetVtable()
    {
        static StorageVtable_14051D2E0 s_tVtable((void*)&sub_0000000140553160, (void*)&sub_0000000140553140);
        return &s_tVtable;
    }
    explicit PolyStorage_14051D2E0(Pool_14051D2E0* pPool)
        : pfnVtable((AnyVtable_14051D2E0)&sub_000000014055DAC0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14051D2E0()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_14051D2E0&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_14051D2E0* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_14051D2E0
{
    PolyStorage_14051D2E0 tPoly; // 0x00
    Pool_14051D2E0* pPool;       // 0x20

    void Reset(Pool_14051D2E0* pNew)
    {
        Pool_14051D2E0* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_14051D2E0
{
    PoolData_14051D2E0* pBegin;    // 0x00
    PoolData_14051D2E0* pEnd;      // 0x08
    PoolData_14051D2E0* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_140174EA0;
void sub_0000000140174EA0(Vector_140174EA0* pVector, unsigned long long nSize);   // 0x0000000140174EA0

struct Registry_14051D2E0
{
    PoolVector_14051D2E0 tPools; // 0x00

    Pool_14051D2E0& sub_000000014051D2E0();
};

// 0x000000014051D2E0
Pool_14051D2E0& Registry_14051D2E0::sub_000000014051D2E0()
{
    const unsigned int nIndex = TypeIndex_14051D2E0();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0((Vector_140174EA0*)&tPools, nIndex + 1ull);
    PoolData_14051D2E0& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14051D2E0(sizeof(Pool_14051D2E0), 1)) Pool_14051D2E0());
        tData.tPoly = PolyStorage_14051D2E0(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
