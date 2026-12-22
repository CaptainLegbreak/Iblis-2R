// EnTT: reserves room for 0x2000 components in the pool: the entity array (0x1405A2EB0), then the component array,
// whose elements are copied one by one into the new block.
#include <new>
#include <xmmintrin.h>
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
struct Pool_14058DDA0;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14058DDA0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14058DDA0& Assure();   // 0x000000014058DDA0
};
struct Vector_1405BB780;
struct Element_1405BB780;
void sub_00000001405BB780(Vector_1405BB780* pVector, Element_1405BB780* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405BB780

struct Component_1408AE700
{
    struct Data
    {
        __m128 n00;                              // 0x00
        __m128 n10;                              // 0x10
        __m128 n20;                              // 0x20
        __m128 n30;                              // 0x30
        __m128 n40;                              // 0x40
        __m128 n50;                              // 0x50
    } tData;
    Component_1408AE700(const Component_1408AE700& tOther) : tData(tOther.tData) {}
};
struct Components_1408AE700
{
    Component_1408AE700* pBegin;                   // 0x00
    Component_1408AE700* pEnd;                     // 0x08
    Component_1408AE700* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_1408AE700(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AE700
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_1408AE700 tComponents;           // 0x38
};

inline void Reserve_1408AE700(Components_1408AE700* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_1408AE700* pNew = (Component_1408AE700*)Allocate_1408AE700(nCount * sizeof(Component_1408AE700), 16);
        Component_1408AE700* pDest = pNew;
        Component_1408AE700* pLast = pVector->pEnd;
        for (Component_1408AE700* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_1408AE700(*p);
        sub_00000001405BB780((Vector_1405BB780*)pVector, (Element_1405BB780*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x2000 components in the pool's entity and component arrays.
// 0x00000001408AE700
void sub_00000001408AE700(Registry_14058DDA0* pRegistry)
{
    PoolArrays_1408AE700* pPool = reinterpret_cast<PoolArrays_1408AE700*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x2000);
    Reserve_1408AE700(&pPool->tComponents, 0x2000);
}
