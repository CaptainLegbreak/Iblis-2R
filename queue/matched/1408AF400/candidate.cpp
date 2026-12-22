// EnTT: reserves room for 0x100 components in the pool: the entity array (0x1405A2EB0), then the component array.
#include <new>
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
struct Pool_14058D160;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14058D160
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14058D160& Assure();   // 0x000000014058D160
};
struct Component_1408AF400
{
    struct { float x, y; } tPair;           // 0x00
    int n08;                                // 0x08
    Component_1408AF400(const Component_1408AF400& tOther) : tPair(tOther.tPair), n08(tOther.n08) {}
};
struct Components_1408AF400
{
    Component_1408AF400* pBegin;                   // 0x00
    Component_1408AF400* pEnd;                     // 0x08
    Component_1408AF400* pCapacity;                // 0x10
};
struct Vector_1408B7850;
struct Element_1408B7850;
void sub_00000001408B7850(Vector_1408B7850* pThis, Element_1408B7850* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7850

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_1408AF400(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AF400
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_1408AF400 tComponents;           // 0x38
};

inline void Reserve_1408AF400(Components_1408AF400* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_1408AF400* pNew = (Component_1408AF400*)Allocate_1408AF400(nCount * sizeof(Component_1408AF400), 4);
        Component_1408AF400* pDest = pNew;
        Component_1408AF400* pLast = pVector->pEnd;
        for (Component_1408AF400* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_1408AF400(*p);
        sub_00000001408B7850((Vector_1408B7850*)pVector, (Element_1408B7850*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x00000001408AF400
void sub_00000001408AF400(Registry_14058D160* pRegistry)
{
    PoolArrays_1408AF400* pPool = reinterpret_cast<PoolArrays_1408AF400*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x100);
    Reserve_1408AF400(&pPool->tComponents, 0x100);
}

