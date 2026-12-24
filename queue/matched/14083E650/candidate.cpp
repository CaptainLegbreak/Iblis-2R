// EnTT: reserves room for 0x400 components in the pool: the entity array (0x140534580), then the component array,
// whose elements are copied one by one into the new block.
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Registry_14066C7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580
struct Pool_140520FF0;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140520FF0
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_140520FF0& Assure();   // 0x0000000140520FF0
};
struct Vector_1405A4E50;
struct Element_1405A4E50;
struct Entry_1405A4E50;
void sub_00000001405A4E50(Vector_1405A4E50* pVector, Entry_1405A4E50* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405A4E50

struct Counted_14083E650
{
    char unk0x00[0xC4];
    long nUses;                                    // 0xC4
};
struct Component_14083E650
{
    Counted_14083E650* pOwned;                     // 0x00
    int n08;                                       // 0x08
    int n0C;                                       // 0x0C
    int n10;                                       // 0x10

    Component_14083E650(const Component_14083E650& tOther) : pOwned(tOther.pOwned)
    {
        if (pOwned)
            _InterlockedExchangeAdd(&pOwned->nUses, 1);
        n08 = tOther.n08;
        n0C = tOther.n0C;
        n10 = tOther.n10;
    }
};
struct Components_14083E650
{
    Component_14083E650* pBegin;                   // 0x00
    Component_14083E650* pEnd;                     // 0x08
    Component_14083E650* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083E650(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083E650
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_14083E650 tComponents;           // 0x38
};

inline void Reserve_14083E650(Components_14083E650* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_14083E650* pNew = (Component_14083E650*)Allocate_14083E650(nCount * sizeof(Component_14083E650), 8);
        Component_14083E650* pDest = pNew;
        Component_14083E650* pLast = pVector->pEnd;
        for (Component_14083E650* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_14083E650(*p);
        sub_00000001405A4E50((Vector_1405A4E50*)pVector, (Entry_1405A4E50*)((Element_1405A4E50*)pNew), nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x000000014083E650
void sub_000000014083E650(Registry_140520FF0* pRegistry)
{
    PoolArrays_14083E650* pPool = reinterpret_cast<PoolArrays_14083E650*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x400);
    Reserve_14083E650(&pPool->tComponents, 0x400);
}
