// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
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
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Registry_14066C7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

int sub_0000000140844240();   // 0x0000000140844240

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_14085A460;
void* sub_000000014085A460(int nOp, Storage_14085A460* pSrc, void* pDst);   // 0x000000014085A460
void* sub_0000000140857630(void* pThis);   // 0x0000000140857630
struct Any_140857650;
void sub_0000000140857650(Any_140857650* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140857650

struct Ends_14084A260 { void* pEnd; void* pCapacity; };
struct Vector_14084A260
{
    void* pBegin; Ends_14084A260 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_14084A260
{
public:
    SparseSet_14084A260() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14084A260 tSparse;              // 0x08
    Vector_14084A260 tPacked;              // 0x20
    Vector_14084A260 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14084A260 : public SparseSet_14084A260
{
public:
    Pool_14084A260() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001404C4330
    void Slot1() override;   // 0x00000001404C42F0
    void Slot2() override;   // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401765B0

    Vector_14084A260 tFirst;               // 0x50
    Vector_14084A260 tSecond;              // 0x68
    Vector_14084A260 tThird;               // 0x80
};

inline void* Allocate_14084A260(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14084A260)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14084A260
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14084A260(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14084A260
{
    AnyVtable_14084A260 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14084A260* pVtable;  // 0x18

    static const StorageVtable_14084A260* GetVtable()
    {
        static StorageVtable_14084A260 s_tVtable((void*)&sub_0000000140857650, (void*)&sub_0000000140857630);
        return &s_tVtable;
    }
    explicit PolyStorage_14084A260(Pool_14084A260* pPool)
        : pfnVtable((AnyVtable_14084A260)&sub_000000014085A460), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14084A260() { pfnVtable(2, this, nullptr); }
    PolyStorage_14084A260& operator=(PolyStorage_14084A260&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_14084A260* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14084A260
{
    PolyStorage_14084A260 tPoly;           // 0x00
    Pool_14084A260* pPool;                 // 0x20

    void Reset(Pool_14084A260* pNew)
    {
        Pool_14084A260* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct Vector_140174EA0
{
    PoolData_14084A260* pBegin;            // 0x00
    PoolData_14084A260* pEnd;              // 0x08
    PoolData_14084A260* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_14084A260
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_14084A260& Assure();
};

// 0x000000014084A260
Pool_14084A260& Registry_14084A260::Assure()
{
    const unsigned int nIndex = sub_0000000140844240();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_14084A260& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14084A260(sizeof(Pool_14084A260), 1)) Pool_14084A260());
        tData.tPoly = PolyStorage_14084A260(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
