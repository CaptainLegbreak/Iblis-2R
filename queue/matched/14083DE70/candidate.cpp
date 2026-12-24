extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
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

// Allocates through the allocator's table entry, read into a local first, as the original calls it.
inline void* Allocate_14083DE70(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140686760
{
    char aData[0x2C];
};
struct Vector_140686760
{
    Element_140686760* pBegin;                // 0x00
    Element_140686760* pEnd;                  // 0x08
    Element_140686760* pCapacity;             // 0x10

    void ChangeArray(Element_140686760* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140686760
};

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

struct Pool_14084A260;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14084A260
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_14084A260& Assure();   // 0x000000014084A260
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083DE70
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140686760 tComponents;           // 0x38
};

inline void Reserve_14083DE70(Vector_140686760* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140686760* pNew = (Element_140686760*)Allocate_14083DE70(nCount * sizeof(Element_140686760), 4);
        memcpy(pNew, pVector->pBegin, (char*)pVector->pEnd - (char*)pVector->pBegin);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x100 components in the pool's entity and component arrays.
// 0x000000014083DE70
void sub_000000014083DE70(Registry_14084A260* pRegistry)
{
    PoolArrays_14083DE70* pPool = reinterpret_cast<PoolArrays_14083DE70*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x100);
    Reserve_14083DE70(&pPool->tComponents, 0x100);
}
