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

int sub_000000014054ABC0();   // 0x000000014054ABC0

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_140566E60;
void* sub_0000000140566E60(int nOp, Storage_140566E60* pSrc, void* pDst);   // 0x0000000140566E60
void* sub_000000014055D130(void* pThis);   // 0x000000014055D130
struct Any_1401777D0;
void sub_000000014055D150(Any_1401777D0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014055D150

struct Ends_14053CC70 { void* pEnd; void* pCapacity; };
struct Vector_14053CC70
{
    void* pBegin; Ends_14053CC70 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages and the packed entities (the component has no data).
class __declspec(novtable) SparseSet_14053CC70
{
public:
    SparseSet_14053CC70() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14053CC70 tSparse;              // 0x08
    Vector_14053CC70 tPacked;              // 0x20
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14053CC70 : public SparseSet_14053CC70
{
public:
    Pool_14053CC70() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140063C80
    void Slot1() override;   // 0x0000000140063C80
    void Slot2() override;   // 0x0000000140063C80
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140176730

    Vector_14053CC70 tFirst;               // 0x38
    Vector_14053CC70 tSecond;              // 0x50
    Vector_14053CC70 tThird;               // 0x68
};

inline void* Allocate_14053CC70(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14053CC70)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14053CC70
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14053CC70(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14053CC70
{
    AnyVtable_14053CC70 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14053CC70* pVtable;  // 0x18

    static const StorageVtable_14053CC70* GetVtable()
    {
        static StorageVtable_14053CC70 s_tVtable((void*)&sub_000000014055D150, (void*)&sub_000000014055D130);
        return &s_tVtable;
    }
    explicit PolyStorage_14053CC70(Pool_14053CC70* pPool)
        : pfnVtable((AnyVtable_14053CC70)&sub_0000000140566E60), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14053CC70() { pfnVtable(2, this, nullptr); }
    PolyStorage_14053CC70& operator=(PolyStorage_14053CC70&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_14053CC70* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14053CC70
{
    PolyStorage_14053CC70 tPoly;           // 0x00
    Pool_14053CC70* pPool;                 // 0x20

    void Reset(Pool_14053CC70* pNew)
    {
        Pool_14053CC70* pOld = pPool;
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
    PoolData_14053CC70* pBegin;            // 0x00
    PoolData_14053CC70* pEnd;              // 0x08
    PoolData_14053CC70* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_14053CC70
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_14053CC70& Assure();
};

// 0x000000014053CC70
Pool_14053CC70& Registry_14053CC70::Assure()
{
    const unsigned int nIndex = sub_000000014054ABC0();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_14053CC70& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14053CC70(sizeof(Pool_14053CC70), 1)) Pool_14053CC70());
        tData.tPoly = PolyStorage_14053CC70(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
