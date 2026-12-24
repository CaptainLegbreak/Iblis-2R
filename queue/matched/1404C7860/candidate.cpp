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

int sub_00000001404CA680();   // 0x00000001404CA680

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_1404D1460;
void* sub_00000001404D1460(int nOp, Storage_1404D1460* pSrc, void* pDst);   // 0x00000001404D1460
void* sub_00000001404D0530(void* pThis);   // 0x00000001404D0530
struct Any_1401777D0;
void sub_00000001404D0550(Any_1401777D0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001404D0550

struct Ends_1404C7860 { void* pEnd; void* pCapacity; };
struct Vector_1404C7860
{
    void* pBegin; Ends_1404C7860 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_1404C7860
{
public:
    SparseSet_1404C7860() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_1404C7860 tSparse;              // 0x08
    Vector_1404C7860 tPacked;              // 0x20
    Vector_1404C7860 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_1404C7860 : public SparseSet_1404C7860
{
public:
    Pool_1404C7860() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x00000001404C4330
    void Slot1() override;   // 0x00000001404C42F0
    void Slot2() override;   // 0x0000000140174900
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401765B0

    Vector_1404C7860 tFirst;               // 0x50
    Vector_1404C7860 tSecond;              // 0x68
    Vector_1404C7860 tThird;               // 0x80
};

inline void* Allocate_1404C7860(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_1404C7860)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_1404C7860
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_1404C7860(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_1404C7860
{
    AnyVtable_1404C7860 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_1404C7860* pVtable;  // 0x18

    static const StorageVtable_1404C7860* GetVtable()
    {
        static StorageVtable_1404C7860 s_tVtable((void*)&sub_00000001404D0550, (void*)&sub_00000001404D0530);
        return &s_tVtable;
    }
    explicit PolyStorage_1404C7860(Pool_1404C7860* pPool)
        : pfnVtable((AnyVtable_1404C7860)&sub_00000001404D1460), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_1404C7860() { pfnVtable(2, this, nullptr); }
    PolyStorage_1404C7860& operator=(PolyStorage_1404C7860&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_1404C7860* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_1404C7860
{
    PolyStorage_1404C7860 tPoly;           // 0x00
    Pool_1404C7860* pPool;                 // 0x20

    void Reset(Pool_1404C7860* pNew)
    {
        Pool_1404C7860* pOld = pPool;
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
    PoolData_1404C7860* pBegin;            // 0x00
    PoolData_1404C7860* pEnd;              // 0x08
    PoolData_1404C7860* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_1404C7860
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_1404C7860& Assure();
};

// 0x00000001404C7860
Pool_1404C7860& Registry_1404C7860::Assure()
{
    const unsigned int nIndex = sub_00000001404CA680();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_1404C7860& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_1404C7860(sizeof(Pool_1404C7860), 1)) Pool_1404C7860());
        tData.tPoly = PolyStorage_1404C7860(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
