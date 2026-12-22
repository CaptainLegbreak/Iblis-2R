// EnTT: reserves room for 0x400 components in the pool: the entity array (0x1405A2EB0), then the component array,
// whose elements are copied one by one into the new block.
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorVtbl_14053D7B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_14053D7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0
struct Pool_14058F9C0;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14058F9C0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14058F9C0& Assure();   // 0x000000014058F9C0
};
struct Vector_140613E40;
struct Element_140613E40;
struct Entry_140613E40;
void sub_0000000140613E40(Vector_140613E40* pVector, Entry_140613E40* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140613E40

struct Counted_1408AFA50
{
    char unk0x00[0xC4];
    long nUses;                                    // 0xC4
};
struct Component_1408AFA50
{
    Counted_1408AFA50* pOwned;                     // 0x00
    int n08;                                       // 0x08
    int n0C;                                       // 0x0C
    int n10;                                       // 0x10

    Component_1408AFA50(const Component_1408AFA50& tOther) : pOwned(tOther.pOwned)
    {
        if (pOwned)
            _InterlockedExchangeAdd(&pOwned->nUses, 1);
        n08 = tOther.n08;
        n0C = tOther.n0C;
        n10 = tOther.n10;
    }
};
struct Components_1408AFA50
{
    Component_1408AFA50* pBegin;                   // 0x00
    Component_1408AFA50* pEnd;                     // 0x08
    Component_1408AFA50* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_1408AFA50(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AFA50
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_1408AFA50 tComponents;           // 0x38
};

inline void Reserve_1408AFA50(Components_1408AFA50* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_1408AFA50* pNew = (Component_1408AFA50*)Allocate_1408AFA50(nCount * sizeof(Component_1408AFA50), 8);
        Component_1408AFA50* pDest = pNew;
        Component_1408AFA50* pLast = pVector->pEnd;
        for (Component_1408AFA50* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_1408AFA50(*p);
        sub_0000000140613E40((Vector_140613E40*)pVector, (Entry_140613E40*)((Element_140613E40*)pNew), nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AFA50
void sub_00000001408AFA50(Registry_14058F9C0* pRegistry)
{
    PoolArrays_1408AFA50* pPool = reinterpret_cast<PoolArrays_1408AFA50*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AFA50(&pPool->tComponents, 0x400);
}
