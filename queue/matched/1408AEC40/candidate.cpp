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
inline void* Allocate_1408AEC40(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140710950
{
    char aData[0xb98];
};
struct Vector_140710950
{
    Element_140710950* pBegin;                // 0x00
    Element_140710950* pEnd;                  // 0x08
    Element_140710950* pCapacity;             // 0x10

    void ChangeArray(Element_140710950* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140710950
};

struct Element_1407109F0;
void sub_00000001407109F0(void* pUnused, const Element_1407109F0* pFirst, const Element_1407109F0* pLast, Element_1407109F0* pDest);   // 0x00000001407109F0

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_14070F680;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14070F680
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_14070F680& Assure();   // 0x000000014070F680
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AEC40
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140710950 tComponents;           // 0x38
};

inline void Reserve_1408AEC40(Vector_140710950* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140710950* pNew = (Element_140710950*)Allocate_1408AEC40(nCount * sizeof(Element_140710950), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001407109F0((void*)8, (const Element_1407109F0*)pVector->pBegin, (const Element_1407109F0*)pVector->pEnd, (Element_1407109F0*)pNew);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AEC40
void sub_00000001408AEC40(Registry_14070F680* pRegistry)
{
    PoolArrays_1408AEC40* pPool = reinterpret_cast<PoolArrays_1408AEC40*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AEC40(&pPool->tComponents, 0x400);
}
