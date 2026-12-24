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
struct Pool_140538270;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140538270
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_140538270& Assure();   // 0x0000000140538270
};
struct Element_140846BE0;
struct Vector_140846BE0
{
    void ChangeArray(Element_140846BE0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846BE0
};

struct Component_14083E900
{
    struct Data
    {
        struct { float a[4]; } t00;                // 0x00
        struct { float a[4]; } t10;                // 0x10
        struct { float a[4]; } t20;                // 0x20
        struct { float a[2]; } t30;                // 0x30
    } tData;
    Component_14083E900(const Component_14083E900& tOther) : tData(tOther.tData) {}
};
struct Components_14083E900
{
    Component_14083E900* pBegin;                   // 0x00
    Component_14083E900* pEnd;                     // 0x08
    Component_14083E900* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083E900(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083E900
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_14083E900 tComponents;           // 0x38
};

inline void Reserve_14083E900(Components_14083E900* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_14083E900* pNew = (Component_14083E900*)Allocate_14083E900(nCount * sizeof(Component_14083E900), 4);
        Component_14083E900* pDest = pNew;
        Component_14083E900* pLast = pVector->pEnd;
        for (Component_14083E900* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_14083E900(*p);
        ((Vector_140846BE0*)pVector)->ChangeArray((Element_140846BE0*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x000000014083E900
void sub_000000014083E900(Registry_140538270* pRegistry)
{
    PoolArrays_14083E900* pPool = reinterpret_cast<PoolArrays_14083E900*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x100);
    Reserve_14083E900(&pPool->tComponents, 0x100);
}
