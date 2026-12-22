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
inline void* Allocate_1408B0180(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1408B7F50
{
    char aData[0x30];
};
struct Vector_1408B7F50
{
    Element_1408B7F50* pBegin;                // 0x00
    Element_1408B7F50* pEnd;                  // 0x08
    Element_1408B7F50* pCapacity;             // 0x10

    void ChangeArray(Element_1408B7F50* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7F50
};

struct Element_1408B7FF0;
struct Element_00000001408B7FF0;
void sub_00000001408B7FF0(void* pUnused, const Element_00000001408B7FF0* pFirst, const Element_00000001408B7FF0* pLast, Element_00000001408B7FF0* pDest);   // 0x00000001408B7FF0

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_1405A7E60;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1405A7E60
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1405A7E60& Assure();   // 0x00000001405A7E60
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408B0180
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1408B7F50 tComponents;           // 0x38
};

inline void Reserve_1408B0180(Vector_1408B7F50* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1408B7F50* pNew = (Element_1408B7F50*)Allocate_1408B0180(nCount * sizeof(Element_1408B7F50), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001408B7FF0((void*)8, (const Element_00000001408B7FF0*)((const Element_1408B7FF0*)pVector->pBegin), (const Element_00000001408B7FF0*)((const Element_1408B7FF0*)pVector->pEnd), (Element_00000001408B7FF0*)((Element_1408B7FF0*)pNew));
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x5000 components in the pool's entity and component arrays.
// 0x00000001408B0180
void sub_00000001408B0180(Registry_1405A7E60* pRegistry)
{
    PoolArrays_1408B0180* pPool = reinterpret_cast<PoolArrays_1408B0180*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x5000);
    Reserve_1408B0180(&pPool->tComponents, 0x5000);
}
