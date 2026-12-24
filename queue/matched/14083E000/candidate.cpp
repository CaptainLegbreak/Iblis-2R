// EnTT: reserves room for 0x100 components in the pool: the entity array (0x140534580), then the component array.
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
struct Pool_14051E790;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14051E790
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_14051E790& Assure();   // 0x000000014051E790
};
struct Component_14083E000
{
    struct { float x, y; } tPair;           // 0x00
    int n08;                                // 0x08
    Component_14083E000(const Component_14083E000& tOther) : tPair(tOther.tPair), n08(tOther.n08) {}
};
struct Components_14083E000
{
    Component_14083E000* pBegin;                   // 0x00
    Component_14083E000* pEnd;                     // 0x08
    Component_14083E000* pCapacity;                // 0x10
};
struct Vector_1408463D0;
struct Element_1408463D0;
void sub_00000001408463D0(Vector_1408463D0* pThis, Element_1408463D0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408463D0

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083E000(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083E000
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_14083E000 tComponents;           // 0x38
};

inline void Reserve_14083E000(Components_14083E000* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_14083E000* pNew = (Component_14083E000*)Allocate_14083E000(nCount * sizeof(Component_14083E000), 4);
        Component_14083E000* pDest = pNew;
        Component_14083E000* pLast = pVector->pEnd;
        for (Component_14083E000* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_14083E000(*p);
        sub_00000001408463D0((Vector_1408463D0*)pVector, (Element_1408463D0*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x000000014083E000
void sub_000000014083E000(Registry_14051E790* pRegistry)
{
    PoolArrays_14083E000* pPool = reinterpret_cast<PoolArrays_14083E000*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x100);
    Reserve_14083E000(&pPool->tComponents, 0x100);
}

