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
inline void* Allocate_1408AED10(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140839E00
{
    char aData[0xc0];
};
struct Vector_140839E00
{
    Element_140839E00* pBegin;                // 0x00
    Element_140839E00* pEnd;                  // 0x08
    Element_140839E00* pLimit;                // 0x10

    void Adopt(Element_140839E00* pData, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140839E00
};

struct Element_00000001408B7CD0;
void sub_00000001408B7CD0(void* pUnused, const Element_00000001408B7CD0* pFirst, const Element_00000001408B7CD0* pLast, Element_00000001408B7CD0* pDest);   // 0x00000001408B7CD0

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_140592A40;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140592A40
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_140592A40& Assure();   // 0x0000000140592A40
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AED10
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140839E00 tComponents;           // 0x38
};

inline void Reserve_1408AED10(Vector_140839E00* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pLimit - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140839E00* pNew = (Element_140839E00*)Allocate_1408AED10(nCount * sizeof(Element_140839E00), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001408B7CD0((void*)8, (const Element_00000001408B7CD0*)pVector->pBegin, (const Element_00000001408B7CD0*)pVector->pEnd, (Element_00000001408B7CD0*)pNew);
        pVector->Adopt(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AED10
void sub_00000001408AED10(Registry_140592A40* pRegistry)
{
    PoolArrays_1408AED10* pPool = reinterpret_cast<PoolArrays_1408AED10*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AED10(&pPool->tComponents, 0x400);
}
