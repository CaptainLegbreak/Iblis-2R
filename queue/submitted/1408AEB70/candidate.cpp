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
inline void* Allocate_1408AEB70(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140839B70
{
    char aData[0x128];
};
struct Vector_140839B70
{
    Element_140839B70* pBegin;                // 0x00
    Element_140839B70* pEnd;                  // 0x08
    Element_140839B70* pCapacity;             // 0x10

    void ChangeArray(Element_140839B70* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140839B70
};

struct Element_140839C00;
struct Record;
void sub_0000000140839C00(void* pUnused, const Record* pFirst, const Record* pLast, Record* pDest);   // 0x0000000140839C00

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_1407059B0;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1407059B0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1407059B0& Assure();   // 0x00000001407059B0
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AEB70
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140839B70 tComponents;           // 0x38
};

inline void Reserve_1408AEB70(Vector_140839B70* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140839B70* pNew = (Element_140839B70*)Allocate_1408AEB70(nCount * sizeof(Element_140839B70), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_0000000140839C00((void*)8, (const Record*)((const Element_140839C00*)pVector->pBegin), (const Record*)((const Element_140839C00*)pVector->pEnd), (Record*)((Element_140839C00*)pNew));
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x00000001408AEB70
void sub_00000001408AEB70(Registry_1407059B0* pRegistry)
{
    PoolArrays_1408AEB70* pPool = reinterpret_cast<PoolArrays_1408AEB70*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x400);
    Reserve_1408AEB70(&pPool->tComponents, 0x400);
}
