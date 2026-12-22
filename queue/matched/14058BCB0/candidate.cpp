// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
// iblis: std:c++17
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
IAllocator_14053D7B0* sub_00000001406DC3E0(); // 0x00000001406DC3E0

extern int g_0000000141F6C978; // 0x0000000141F6C978

// entt::type_seq<Component>::value(): the first call takes the next number from the shared counter.
inline unsigned int TypeIndex_14058BCB0()
{
    static const int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond); // 0x00000001401AE050

struct Storage_14053FD00;
struct Storage_1405CC670;
void* sub_00000001405CC670(int nOp, Storage_1405CC670* pSrc, void* pDst);   // 0x00000001405CC670
void* sub_00000001405C1C50(void* pThis);                                  // 0x00000001405C1C50
struct Any_1401B5120;
struct Any_1405C1C70;
void sub_00000001405C1C70(Any_1405C1C70* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C1C70

struct Ends_14058BCB0
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_14058BCB0
{
    void* pBegin;
    Ends_14058BCB0 tEnds;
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
class __declspec(novtable) SparseSet_14058BCB0
{
  public:
    SparseSet_14058BCB0()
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

    Vector_14058BCB0 tSparse; // 0x08
    Vector_14058BCB0 tPacked; // 0x20
    Vector_14058BCB0 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14058BCB0 : public SparseSet_14058BCB0
{
  public:
    Pool_14058BCB0()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x0000000140538A10
    void Slot1() override;                       // 0x00000001405389F0
    void Slot2() override;                       // 0x00000001401B2250
    void* Destroy(unsigned int nFlags) override; // 0x00000001401B3F00

    Vector_14058BCB0 tFirst;  // 0x50
    Vector_14058BCB0 tSecond; // 0x68
    Vector_14058BCB0 tThird;  // 0x80
};

inline void* Allocate_14058BCB0(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_14058BCB0)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14058BCB0
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_14058BCB0(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14058BCB0
{
    AnyVtable_14058BCB0 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14058BCB0* pVtable; // 0x18

    static const StorageVtable_14058BCB0* GetVtable()
    {
        static StorageVtable_14058BCB0 s_tVtable((void*)&sub_00000001405C1C70, (void*)&sub_00000001405C1C50);
        return &s_tVtable;
    }
    explicit PolyStorage_14058BCB0(Pool_14058BCB0* pPool)
        : pfnVtable((AnyVtable_14058BCB0)&sub_00000001405CC670), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14058BCB0()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_14058BCB0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_14058BCB0* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_14058BCB0
{
    PolyStorage_14058BCB0 tPoly; // 0x00
    Pool_14058BCB0* pPool;       // 0x20

    void Reset(Pool_14058BCB0* pNew)
    {
        Pool_14058BCB0* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_14058BCB0
{
    PoolData_14058BCB0* pBegin;    // 0x00
    PoolData_14058BCB0* pEnd;      // 0x08
    PoolData_14058BCB0* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_1401B27F0;
void sub_00000001401B27F0(Vector_1401B27F0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_14058BCB0
{
    PoolVector_14058BCB0 tPools; // 0x00

    Pool_14058BCB0& sub_000000014058BCB0();
};

// 0x000000014058BCB0
Pool_14058BCB0& Registry_14058BCB0::sub_000000014058BCB0()
{
    const unsigned int nIndex = TypeIndex_14058BCB0();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0((Vector_1401B27F0*)&tPools, nIndex + 1ull);
    PoolData_14058BCB0& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14058BCB0(sizeof(Pool_14058BCB0), 1)) Pool_14058BCB0());
        tData.tPoly = PolyStorage_14058BCB0(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
