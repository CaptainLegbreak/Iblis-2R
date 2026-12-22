// EnTT: basic_registry::assure<Component>: the component's pool, made on first use, with its poly_storage view.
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
struct AllocatorVtbl_14053D7B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_14053D7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

int sub_0000000140638430();   // 0x0000000140638430

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct Storage_14063FBC0;
void* sub_000000014063FBC0(int nOp, Storage_14063FBC0* pSrc, void* pDst);   // 0x000000014063FBC0
void* sub_000000014063E4E0(void* pThis);   // 0x000000014063E4E0
struct Holder_14063E500;
void sub_000000014063E500(Holder_14063E500* pHolder, void* pArg1, void* pArg2, void* pArg3);   // 0x000000014063E500

struct Ends_14063A300 { void* pEnd; void* pCapacity; };
struct Vector_14063A300
{
    void* pBegin; Ends_14063A300 tEnds;
    void ZeroV() { pBegin = nullptr; tEnds.pEnd = nullptr; *(void* volatile*)&tEnds.pCapacity = nullptr; }
    void Zero() { pBegin = nullptr; tEnds.pEnd = nullptr; tEnds.pCapacity = nullptr; }
};
// entt::basic_sparse_set: the sparse pages, the packed entities and the paged payload.
class __declspec(novtable) SparseSet_14063A300
{
public:
    SparseSet_14063A300() { memset(&tSparse.tEnds, 0, 16); memset(&tPacked.tEnds, 0, 16); memset(&tDense.tEnds, 0, 16); tSparse.ZeroV(); tPacked.ZeroV(); tDense.ZeroV(); }

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void* Destroy(unsigned int nFlags) = 0;

    Vector_14063A300 tSparse;              // 0x08
    Vector_14063A300 tPacked;              // 0x20
    Vector_14063A300 tDense;               // 0x38
};

// The component's storage: the sparse set, then its on_construct, on_destroy and on_update signals.
class Pool_14063A300 : public SparseSet_14063A300
{
public:
    Pool_14063A300() { tFirst.Zero(); tSecond.Zero(); tThird.Zero(); }

    void Slot0() override;   // 0x0000000140638B70
    void Slot1() override;   // 0x0000000140638B20
    void Slot2() override;   // 0x00000001401B2250
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401B3F00

    Vector_14063A300 tFirst;               // 0x50
    Vector_14063A300 tSecond;              // 0x68
    Vector_14063A300 tThird;               // 0x80
};

inline void* Allocate_14063A300(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

typedef void* (*AnyVtable_14063A300)(int nOp, void* pSource, void* pDest);

// poly_storage: a reference to the pool as a basic_any, with the table of the operations on it.
struct StorageVtable_14063A300
{
    void* pfnFirst;                         // 0x00
    void* pfnSecond;                        // 0x08

    StorageVtable_14063A300(void* pfnA, void* pfnB)
    {
        pfnSecond = pfnB;
        pfnFirst = pfnA;
    }
};

struct PolyStorage_14063A300
{
    AnyVtable_14063A300 pfnVtable;         // 0x00
    void* pInstance;                        // 0x08
    void* pUnused10;                        // 0x10
    const StorageVtable_14063A300* pVtable;  // 0x18

    static const StorageVtable_14063A300* GetVtable()
    {
        static StorageVtable_14063A300 s_tVtable((void*)&sub_000000014063E500, (void*)&sub_000000014063E4E0);
        return &s_tVtable;
    }
    explicit PolyStorage_14063A300(Pool_14063A300* pPool)
        : pfnVtable((AnyVtable_14063A300)&sub_000000014063FBC0), pInstance(pPool), pVtable(GetVtable())
    {
    }
    ~PolyStorage_14063A300() { pfnVtable(2, this, nullptr); }
    PolyStorage_14063A300& operator=(PolyStorage_14063A300&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        const StorageVtable_14063A300* pOther = other.pVtable;
        other.pVtable = pVtable;
        pVtable = pOther;
        return *this;
    }
};

struct PoolData_14063A300
{
    PolyStorage_14063A300 tPoly;           // 0x00
    Pool_14063A300* pPool;                 // 0x20

    void Reset(Pool_14063A300* pNew)
    {
        Pool_14063A300* pOld = pPool;
        pPool = pNew;
        if (pOld)
        {
            IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
            pOld->Destroy(0);
            pAllocator->Free(pOld);
        }
    }
};

struct PoolVector_1401B15C0
{
    PoolData_14063A300* pBegin;            // 0x00
    PoolData_14063A300* pEnd;              // 0x08
    PoolData_14063A300* pCapacity;         // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
void sub_00000001401B27F0(PoolVector_1401B15C0* pVector, unsigned long long nSize);   // 0x00000001401B27F0

struct Registry_14063A300
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14063A300& Assure();
};

// 0x000000014063A300
Pool_14063A300& Registry_14063A300::Assure()
{
    const unsigned int nIndex = sub_0000000140638430();
    if (nIndex >= tPools.size())
        sub_00000001401B27F0(&tPools, nIndex + 1ull);
    PoolData_14063A300& tData = tPools.pBegin[nIndex];
    if (!tData.pPool)
    {
        tData.Reset(new (Allocate_14063A300(sizeof(Pool_14063A300), 1)) Pool_14063A300());
        tData.tPoly = PolyStorage_14063A300(tData.pPool);
    }
    return *tPools.pBegin[nIndex].pPool;
}
