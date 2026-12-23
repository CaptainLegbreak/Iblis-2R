extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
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
inline void* Allocate_1408AF270(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1408B79D0
{
    char aData[0x2C];
};
struct Vector_1408B79D0
{
    Element_1408B79D0* pBegin;                // 0x00
    Element_1408B79D0* pEnd;                  // 0x08
    Element_1408B79D0* pCapacity;             // 0x10

    void ChangeArray(Element_1408B79D0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B79D0
};

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_1408BB760;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1408BB760
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1408BB760& Assure();   // 0x00000001408BB760
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AF270
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1408B79D0 tComponents;           // 0x38
};

inline void Reserve_1408AF270(Vector_1408B79D0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1408B79D0* pNew = (Element_1408B79D0*)Allocate_1408AF270(nCount * sizeof(Element_1408B79D0), 4);
        memcpy(pNew, pVector->pBegin, (char*)pVector->pEnd - (char*)pVector->pBegin);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x00000001408AF270
void sub_00000001408AF270(Registry_1408BB760* pRegistry)
{
    PoolArrays_1408AF270* pPool = reinterpret_cast<PoolArrays_1408AF270*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x100);
    Reserve_1408AF270(&pPool->tComponents, 0x100);
}
