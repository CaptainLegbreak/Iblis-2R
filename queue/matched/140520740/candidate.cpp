// Ported by tools/clone_port.py from the verified 0x0000000140523940 (Registry_140523940::Assure): the same code once relocations are masked.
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

int sub_000000014052CB00();   // 0x000000014052CB00

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_14055EE00;
void* sub_000000014055EE00(int nOp, Storage_14055EE00* pSrc, void* pDst);   // 0x000000014055EE00
void* sub_00000001405547B0(void* pThis);   // 0x00000001405547B0
struct Any_1401777D0;
void sub_00000001405547D0(Any_1401777D0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405547D0

struct Ends_140523940 { void* pEnd; void* pCapacity; };
struct Vector_140523940
{
    void* pBegin; Ends_140523940 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140523940
{
public:
    SparseSet_140523940() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140523940 tSparse;              // 0x08
    Vector_140523940 tPacked;              // 0x20
    Vector_140523940 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140523940 : public SparseSet_140523940
{
public:
    Pool_140523940() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140508B50
    void Slot1() override;   // 0x0000000140508A40
    void Slot2() override;   // 0x00000001405089C0
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140529F30

    Vector_140523940 tFirst;               // 0x50
    Vector_140523940 tSecond;              // 0x68
    Vector_140523940 tThird;               // 0x80
};

inline void* Allocate_140523940(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140523940)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140523940
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140523940(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140523940
{
    AnyVtable_140523940 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140523940* pVtable;  // 0x18

    static const StorageVtable_140523940* GetVtable()
    {
        static StorageVtable_140523940 s_tVtable((void*)&sub_00000001405547D0, (void*)&sub_00000001405547B0);
        return &s_tVtable;
    }
    explicit PolyStorage_140523940(Pool_140523940* pPool)
        : pfnVtable((AnyVtable_140523940)&sub_000000014055EE00), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140523940() { pfnVtable(2, this, nullptr); }
    PolyStorage_140523940& operator=(PolyStorage_140523940&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_140523940* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140523940
{
    PolyStorage_140523940 tPoly;           // 0x00
    Pool_140523940* pPool;                 // 0x20

    void Reset(Pool_140523940* pNew)
    {
        Pool_140523940* pOld = pPool;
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
    PoolData_140523940* pBegin;            // 0x00
    PoolData_140523940* pEnd;              // 0x08
    PoolData_140523940* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_140523940
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_140523940& sub_0000000140520740();
};

// 0x0000000140520740
Pool_140523940& Registry_140523940::sub_0000000140520740()
{
    const unsigned int nIndex = sub_000000014052CB00();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_140523940& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140523940(sizeof(Pool_140523940), 1)) Pool_140523940());
        tData.tPoly = PolyStorage_140523940(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
