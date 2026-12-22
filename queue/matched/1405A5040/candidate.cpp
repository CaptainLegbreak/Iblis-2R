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
inline unsigned int TypeIndex_1405A5040()
{
    static const int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond); // 0x00000001401AE050

struct Storage_14053FD00;
struct Storage_1405D2E50;
void* sub_00000001405D2E50(int nOp, Storage_1405D2E50* pSrc, void* pDst);   // 0x00000001405D2E50
void* sub_00000001405C89B0(void* pThis);                                  // 0x00000001405C89B0
struct Any_1401B5120;
struct Any_1405C89D0;
void sub_00000001405C89D0(Any_1405C89D0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C89D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Ends_1405A5040
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_1405A5040
{
    void* pBegin;
    Ends_1405A5040 tEnds;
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
class __declspec(novtable) SparseSet_1405A5040
{
  public:
    SparseSet_1405A5040()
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

    Vector_1405A5040 tSparse; // 0x08
    Vector_1405A5040 tPacked; // 0x20
    Vector_1405A5040 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1405A5040 : public SparseSet_1405A5040
{
  public:
    Pool_1405A5040()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x00000001405A0D80
    void Slot1() override;                       // 0x00000001405A0CB0
    void Slot2() override;                       // 0x00000001405A0C50
    void* Destroy(unsigned int nFlags) override; // 0x00000001405B77C0

    Vector_1405A5040 tFirst;  // 0x50
    Vector_1405A5040 tSecond; // 0x68
    Vector_1405A5040 tThird;  // 0x80
};

inline void* Allocate_1405A5040(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_1405A5040)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1405A5040
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_1405A5040(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1405A5040
{
    AnyVtable_1405A5040 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1405A5040* pVtable; // 0x18

    static const StorageVtable_1405A5040* GetVtable()
    {
        static StorageVtable_1405A5040 s_tVtable((void*)&sub_00000001405C89D0, (void*)&sub_00000001405C89B0);
        return &s_tVtable;
    }
    explicit PolyStorage_1405A5040(Pool_1405A5040* pPool)
        : pfnVtable((AnyVtable_1405A5040)&sub_00000001405D2E50), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1405A5040()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_1405A5040&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_1405A5040* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_1405A5040
{
    PolyStorage_1405A5040 tPoly; // 0x00
    Pool_1405A5040* pPool;       // 0x20

    void Reset(Pool_1405A5040* pNew)
    {
        Pool_1405A5040* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_1405A5040
{
    PoolData_1405A5040* pBegin;    // 0x00
    PoolData_1405A5040* pEnd;      // 0x08
    PoolData_1405A5040* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_1401B27F0;
void sub_00000001401B27F0(Vector_1401B27F0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_1405A5040
{
    PoolVector_1405A5040 tPools; // 0x00

    Pool_1405A5040& Assure();
};

// 0x00000001405A5040
Pool_1405A5040& Registry_1405A5040::Assure()
{
    const unsigned int nIndex = TypeIndex_1405A5040();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0((Vector_1401B27F0*)&tPools, nIndex + 1ull);
    PoolData_1405A5040& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1405A5040(sizeof(Pool_1405A5040), 1)) Pool_1405A5040());
        tData.tPoly = PolyStorage_1405A5040(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
