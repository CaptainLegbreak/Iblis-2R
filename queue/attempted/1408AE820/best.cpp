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

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_1408AE820(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140839FC0
{
    char aData[0xC8];
};
struct Vector_140839FC0
{
    Element_140839FC0* pFirst;                // 0x00
    Element_140839FC0* pLast;                 // 0x08
    Element_140839FC0* pEnd;                  // 0x10

    void sub_0000000140839FC0(Element_140839FC0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140839FC0
};

struct Element_14083A080;
struct Element_000000014083A080;
void sub_000000014083A080(void* pUnused, const Element_000000014083A080* pFirst, const Element_000000014083A080* pLast, Element_000000014083A080* pDest);   // 0x000000014083A080

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_1406F8E90;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1406F8E90
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1406F8E90& Assure();   // 0x00000001406F8E90
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AE820
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140839FC0 tComponents;           // 0x38
};

inline void Reserve_1408AE820(Vector_140839FC0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pEnd - pVector->pFirst) < nCount)
    {
        unsigned long long nSize = pVector->pLast - pVector->pFirst;
        Element_140839FC0* pNew = (Element_140839FC0*)Allocate_1408AE820(nCount * sizeof(Element_140839FC0), 8);
        sub_000000014083A080((void*)8, (const Element_000000014083A080*)((const Element_14083A080*)pVector->pFirst), (const Element_000000014083A080*)((const Element_14083A080*)pVector->pLast), (Element_000000014083A080*)((Element_14083A080*)pNew));
        pVector->sub_0000000140839FC0(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AE820
void sub_00000001408AE820(Registry_1406F8E90* pRegistry)
{
    PoolArrays_1408AE820* pPool = reinterpret_cast<PoolArrays_1408AE820*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AE820(&pPool->tComponents, 0x400);
}
