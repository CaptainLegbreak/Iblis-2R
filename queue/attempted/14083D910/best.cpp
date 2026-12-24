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
inline void* Allocate_14083D910(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1407C8C40
{
    char aData[0xc0];
};
struct Vector_1407C8C40
{
    Element_1407C8C40* pBegin;                // 0x00
    Element_1407C8C40* pEnd;                  // 0x08
    Element_1407C8C40* pLimit;                // 0x10

    void Adopt(Element_1407C8C40* pData, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001407C8C40
};

struct Element_00000001408467D0;
void sub_00000001408467D0(void* pUnused, const Element_00000001408467D0* pFirst, const Element_00000001408467D0* pLast, Element_00000001408467D0* pDest);   // 0x00000001408467D0

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

struct Pool_1405240B0;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_1405240B0
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_1405240B0& Assure();   // 0x00000001405240B0
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083D910
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1407C8C40 tComponents;           // 0x38
};

inline void Reserve_14083D910(Vector_1407C8C40* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pLimit - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1407C8C40* pNew = (Element_1407C8C40*)Allocate_14083D910(nCount * sizeof(Element_1407C8C40), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001408467D0((void*)8, (const Element_00000001408467D0*)pVector->pBegin, (const Element_00000001408467D0*)pVector->pEnd, (Element_00000001408467D0*)pNew);
        pVector->Adopt(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x000000014083D910
void sub_000000014083D910(Registry_1405240B0* pRegistry)
{
    PoolArrays_14083D910* pPool = reinterpret_cast<PoolArrays_14083D910*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x400);
    Reserve_14083D910(&pPool->tComponents, 0x400);
}
