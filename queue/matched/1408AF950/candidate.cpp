// EnTT: reserves room for 0x400 components in the pool: the entity array (0x1405A2EB0), then the component array,
// whose elements are copied one by one into the new block.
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
struct Pool_140548960;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140548960
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_140548960& Assure();   // 0x0000000140548960
};
struct Vector_1405FD380;
struct Element_1405FD380;
void sub_00000001405FD380(Vector_1405FD380* pVector, Element_1405FD380* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405FD380

struct Component_1408AF950
{
    struct Data
    {
        struct { float a[4]; } t00;                // 0x00
        struct { float a[4]; } t10;                // 0x10
        struct { float a[4]; } t20;                // 0x20
    } tData;
    Component_1408AF950(const Component_1408AF950& tOther) : tData(tOther.tData) {}
};
struct Components_1408AF950
{
    Component_1408AF950* pBegin;                   // 0x00
    Component_1408AF950* pEnd;                     // 0x08
    Component_1408AF950* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_1408AF950(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AF950
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_1408AF950 tComponents;           // 0x38
};

inline void Reserve_1408AF950(Components_1408AF950* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_1408AF950* pNew = (Component_1408AF950*)Allocate_1408AF950(nCount * sizeof(Component_1408AF950), 8);
        Component_1408AF950* pDest = pNew;
        Component_1408AF950* pLast = pVector->pEnd;
        for (Component_1408AF950* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_1408AF950(*p);
        sub_00000001405FD380((Vector_1405FD380*)pVector, (Element_1405FD380*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AF950
void sub_00000001408AF950(Registry_140548960* pRegistry)
{
    PoolArrays_1408AF950* pPool = reinterpret_cast<PoolArrays_1408AF950*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AF950(&pPool->tComponents, 0x400);
}
