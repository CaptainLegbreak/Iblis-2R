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
inline void* Allocate_14083D840(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1406A0C50
{
    char aData[0xb98];
};
struct Vector_1406A0C50
{
    Element_1406A0C50* pBegin;                // 0x00
    Element_1406A0C50* pEnd;                  // 0x08
    Element_1406A0C50* pCapacity;             // 0x10

    void ChangeArray(Element_1406A0C50* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001406A0C50
};

struct Element_1406A0CF0;
void sub_00000001406A0CF0(void* pUnused, const Element_1406A0CF0* pFirst, const Element_1406A0CF0* pLast, Element_1406A0CF0* pDest);   // 0x00000001406A0CF0

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

struct Pool_14069F980;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_14069F980
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_14069F980& Assure();   // 0x000000014069F980
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083D840
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1406A0C50 tComponents;           // 0x38
};

inline void Reserve_14083D840(Vector_1406A0C50* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1406A0C50* pNew = (Element_1406A0C50*)Allocate_14083D840(nCount * sizeof(Element_1406A0C50), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001406A0CF0((void*)8, (const Element_1406A0CF0*)pVector->pBegin, (const Element_1406A0CF0*)pVector->pEnd, (Element_1406A0CF0*)pNew);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x000000014083D840
void sub_000000014083D840(Registry_14069F980* pRegistry)
{
    PoolArrays_14083D840* pPool = reinterpret_cast<PoolArrays_14083D840*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x400);
    Reserve_14083D840(&pPool->tComponents, 0x400);
}
