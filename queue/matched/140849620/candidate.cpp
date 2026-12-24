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

int sub_000000014054BC40();   // 0x000000014054BC40

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct Storage_140859C10;
void* sub_0000000140859C10(int nOp, Storage_140859C10* pSrc, void* pDst);   // 0x0000000140859C10
void* sub_0000000140856E90(void* pThis);   // 0x0000000140856E90
struct Holder_140856EB0;
void sub_0000000140856EB0(Holder_140856EB0* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140856EB0

struct Ends_140849620 { void* pEnd; void* pCapacity; };
struct Vector_140849620
{
    void* pBegin; Ends_140849620 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_140849620
{
public:
    SparseSet_140849620() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_140849620 tSparse;              // 0x08
    Vector_140849620 tPacked;              // 0x20
    Vector_140849620 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_140849620 : public SparseSet_140849620
{
public:
    Pool_140849620() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140531180
    void Slot1() override;   // 0x00000001405310C0
    void Slot2() override;   // 0x00000001408B5D10
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140549080

    Vector_140849620 tFirst;               // 0x50
    Vector_140849620 tSecond;              // 0x68
    Vector_140849620 tThird;               // 0x80
};

inline void* Allocate_140849620(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_140849620)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_140849620
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_140849620(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_140849620
{
    AnyVtable_140849620 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_140849620* pVtable;  // 0x18

    static const StorageVtable_140849620* GetVtable()
    {
        static StorageVtable_140849620 s_tVtable((void*)&sub_0000000140856EB0, (void*)&sub_0000000140856E90);
        return &s_tVtable;
    }
    explicit PolyStorage_140849620(Pool_140849620* pPool)
        : pfnVtable((AnyVtable_140849620)&sub_0000000140859C10), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_140849620() { pfnVtable(2, this, nullptr); }
    PolyStorage_140849620& operator=(PolyStorage_140849620&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        const StorageVtable_140849620* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_140849620
{
    PolyStorage_140849620 tPoly;           // 0x00
    Pool_140849620* pPool;                 // 0x20

    void Reset(Pool_140849620* pNew)
    {
        Pool_140849620* pOld = pPool;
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
    PoolData_140849620* pBegin;            // 0x00
    PoolData_140849620* pEnd;              // 0x08
    PoolData_140849620* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize);   // 0x0000000140174EA0

struct Registry_140849620
{
    Vector_140174EA0 tPools;           // 0x00

    Pool_140849620& Assure();
};

// 0x0000000140849620
Pool_140849620& Registry_140849620::Assure()
{
    const unsigned int nIndex = sub_000000014054BC40();
    if (nIndex >= tPools.size())
        sub_0000000140174EA0(&tPools, nIndex + 1ull);
    PoolData_140849620& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_140849620(sizeof(Pool_140849620), 1)) Pool_140849620());
        tData.tPoly = PolyStorage_140849620(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
