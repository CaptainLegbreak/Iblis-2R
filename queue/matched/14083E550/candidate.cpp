// EnTT: reserves room for 0x400 components in the pool: the entity array (0x140534580), then the component array,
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
struct Pool_1404DA110;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1404DA110
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_1404DA110& Assure();   // 0x00000001404DA110
};
struct Vector_14058E540;
struct Element_14058E540;
void sub_000000014058E540(Vector_14058E540* pVector, Element_14058E540* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x000000014058E540

struct Component_14083E550
{
    struct Data
    {
        struct { float a[4]; } t00;                // 0x00
        struct { float a[4]; } t10;                // 0x10
        struct { float a[4]; } t20;                // 0x20
    } tData;
    Component_14083E550(const Component_14083E550& tOther) : tData(tOther.tData) {}
};
struct Components_14083E550
{
    Component_14083E550* pBegin;                   // 0x00
    Component_14083E550* pEnd;                     // 0x08
    Component_14083E550* pCapacity;                // 0x10
};

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083E550(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083E550
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Components_14083E550 tComponents;           // 0x38
};

inline void Reserve_14083E550(Components_14083E550* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Component_14083E550* pNew = (Component_14083E550*)Allocate_14083E550(nCount * sizeof(Component_14083E550), 8);
        Component_14083E550* pDest = pNew;
        Component_14083E550* pLast = pVector->pEnd;
        for (Component_14083E550* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            new (pDest) Component_14083E550(*p);
        sub_000000014058E540((Vector_14058E540*)pVector, (Element_14058E540*)pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x000000014083E550
void sub_000000014083E550(Registry_1404DA110* pRegistry)
{
    PoolArrays_14083E550* pPool = reinterpret_cast<PoolArrays_14083E550*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x400);
    Reserve_14083E550(&pPool->tComponents, 0x400);
}
