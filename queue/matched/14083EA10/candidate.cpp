// EnTT: reserves room for 0x100 components in the pool: the entity array (0x140534580), then the component array,
// whose elements are copied one by one into the new block.
#include <new>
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
struct Pool_1405375E0;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1405375E0
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_1405375E0& Assure();   // 0x00000001405375E0
};
struct Element_14054CCB0;
struct Vector_14054CCB0
{
    void ChangeArray(Element_14054CCB0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x000000014054CCB0
};

struct Component_14083EA10
{
    struct alignas(16) V { float a[4]; }; V t[6];
};
struct Components_14083EA10
{
    Component_14083EA10* pBegin;                   // 0x00
    Component_14083EA10* pEnd;                     // 0x08
    Component_14083EA10* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083EA10(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083EA10
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_14083EA10 tComponents;           // 0x38
};

inline void Reserve_14083EA10(Components_14083EA10* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_14083EA10* pNew = (Component_14083EA10*)Allocate_14083EA10(nCount * sizeof(Component_14083EA10), 16);
        Component_14083EA10* pDest = pNew;
        Component_14083EA10* pLast = pVector->pEnd;
        for (Component_14083EA10* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_14083EA10(*p);
        ((Vector_14054CCB0*)pVector)->ChangeArray((Element_14054CCB0*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x000000014083EA10
void sub_000000014083EA10(Registry_1405375E0* pRegistry)
{
    PoolArrays_14083EA10* pPool = reinterpret_cast<PoolArrays_14083EA10*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x100);
    Reserve_14083EA10(&pPool->tComponents, 0x100);
}
