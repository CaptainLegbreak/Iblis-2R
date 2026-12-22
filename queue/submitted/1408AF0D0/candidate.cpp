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
inline void* Allocate_1408AF0D0(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1408B7AD0
{
    char aData[40];
};
struct Vector_1408B7AD0
{
    Element_1408B7AD0* pFirst;             // 0x00
    Element_1408B7AD0* pLast;              // 0x08
    Element_1408B7AD0* pEnd;               // 0x10
};
void sub_00000001408B7AD0(Vector_1408B7AD0* pThis, Element_1408B7AD0* pBuffer, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7AD0

struct Vector_1405A2EB0;
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long nCount);   // 0x00000001405A2EB0

struct Pool_1408BAEF0;
struct PoolVector_1401B15C0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1408BAEF0
{
    PoolVector_1401B15C0 tPools;           // 0x00

    Pool_1408BAEF0& Assure();   // 0x00000001408BAEF0
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_1408AF0D0
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1408B7AD0 tComponents;           // 0x38
};

inline void Reserve_1408AF0D0(Vector_1408B7AD0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pEnd - pVector->pFirst) < nCount)
    {
        unsigned long long nSize = pVector->pLast - pVector->pFirst;
        Element_1408B7AD0* pNew = (Element_1408B7AD0*)Allocate_1408AF0D0(nCount * sizeof(Element_1408B7AD0), 4);
        memcpy(pNew, pVector->pFirst, (char*)pVector->pLast - (char*)pVector->pFirst);
        sub_00000001408B7AD0(pVector, pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x00000001408AF0D0
void sub_00000001408AF0D0(Registry_1408BAEF0* pRegistry)
{
    PoolArrays_1408AF0D0* pPool = reinterpret_cast<PoolArrays_1408AF0D0*>(&pRegistry->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aEntities, 0x100);
    Reserve_1408AF0D0(&pPool->tComponents, 0x100);
}
