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
inline unsigned int TypeIndex_1404CDC70()
{
    static const int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond); // 0x0000000140170700

struct Storage_1404D1460;
struct Storage_1404D2900;
void* sub_00000001404D2900(int nOp, Storage_1404D2900* pSrc, void* pDst);   // 0x00000001404D2900
void* sub_00000001404D1A00(void* pThis);                                  // 0x00000001404D1A00
struct Any_1401777D0;
struct Any_1404D1A20;
void sub_00000001404D1A20(Any_1404D1A20* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001404D1A20

struct Ends_1404CDC70
{
    void* pEnd;
    void* pCapacity;
};
struct Vector_1404CDC70
{
    void* pBegin;
    Ends_1404CDC70 tEnds;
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
class __declspec(novtable) SparseSet_1404CDC70
{
  public:
    SparseSet_1404CDC70()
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

    Vector_1404CDC70 tSparse; // 0x08
    Vector_1404CDC70 tPacked; // 0x20
    Vector_1404CDC70 tDense;  // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1404CDC70 : public SparseSet_1404CDC70
{
  public:
    Pool_1404CDC70()
    {
        tFirst.Zero();
        tSecond.Zero();
        tThird.Zero();
    }

    void Slot0() override;                       // 0x00000001404CA170
    void Slot1() override;                       // 0x00000001404CA150
    void Slot2() override;                       // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override; // 0x00000001401765B0

    Vector_1404CDC70 tFirst;  // 0x50
    Vector_1404CDC70 tSecond; // 0x68
    Vector_1404CDC70 tThird;  // 0x80
};

inline void* Allocate_1404CDC70(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    return pAllocator->Allocate(nSize, nAlignment);
}

typedef void* (*AnyVtable_1404CDC70)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1404CDC70
{
    void* pfnFirst;  // 0x00
    void* pfnSecond; // 0x08

    StorageVtable_1404CDC70(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1404CDC70
{
    AnyVtable_1404CDC70 pfnVtable;          // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1404CDC70* pVtable; // 0x18

    static const StorageVtable_1404CDC70* GetVtable()
    {
        static StorageVtable_1404CDC70 s_tVtable((void*)&sub_00000001404D1A20, (void*)&sub_00000001404D1A00);
        return &s_tVtable;
    }
    explicit PolyStorage_1404CDC70(Pool_1404CDC70* pPool)
        : pfnVtable((AnyVtable_1404CDC70)&sub_00000001404D2900), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1404CDC70()
    {
        pfnVtable(2, this, nullptr);
    }
    void operator=(PolyStorage_1404CDC70&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_1404CDC70* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
    }
};

struct PoolData_1404CDC70
{
    PolyStorage_1404CDC70 tPoly; // 0x00
    Pool_1404CDC70* pPool;       // 0x20

    void Reset(Pool_1404CDC70* pNew)
    {
        Pool_1404CDC70* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_1404CDC70
{
    PoolData_1404CDC70* pBegin;    // 0x00
    PoolData_1404CDC70* pEnd;      // 0x08
    PoolData_1404CDC70* pCapacity; // 0x10

    unsigned long long size() const
    {
        { auto r_ = pEnd - pBegin; return r_; }
    }
};
struct Vector_140174EA0;
void sub_0000000140174EA0(Vector_140174EA0* pVector, unsigned long long nSize);   // 0x0000000140174EA0

struct Registry_1404CDC70
{
    PoolVector_1404CDC70 tPools; // 0x00

    Pool_1404CDC70& Assure();
};

// 0x00000001404CDC70
Pool_1404CDC70& Registry_1404CDC70::Assure()
{
    const unsigned int nIndex = TypeIndex_1404CDC70();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0((Vector_140174EA0*)&tPools, nIndex + 1ull);
    PoolData_1404CDC70& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1404CDC70(sizeof(Pool_1404CDC70), 1)) Pool_1404CDC70());
        tData.tPoly = PolyStorage_1404CDC70(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
