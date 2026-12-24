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
inline void* Allocate_14083ED80(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_140846A50
{
    char aData[0x30];
};
struct Vector_140846A50
{
    Element_140846A50* pBegin;                // 0x00
    Element_140846A50* pEnd;                  // 0x08
    Element_140846A50* pCapacity;             // 0x10

    void ChangeArray(Element_140846A50* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846A50
};

struct Element_140846AF0;
struct Element_0000000140846AF0;
void sub_0000000140846AF0(void* pUnused, const Element_0000000140846AF0* pFirst, const Element_0000000140846AF0* pLast, Element_0000000140846AF0* pDest);   // 0x0000000140846AF0

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

struct Pool_140539530;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140539530
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_140539530& Assure();   // 0x0000000140539530
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083ED80
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_140846A50 tComponents;           // 0x38
};

inline void Reserve_14083ED80(Vector_140846A50* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140846A50* pNew = (Element_140846A50*)Allocate_14083ED80(nCount * sizeof(Element_140846A50), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_0000000140846AF0((void*)8, (const Element_0000000140846AF0*)((const Element_140846AF0*)pVector->pBegin), (const Element_0000000140846AF0*)((const Element_140846AF0*)pVector->pEnd), (Element_0000000140846AF0*)((Element_140846AF0*)pNew));
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x5000 components in the pool's entity and component arrays.
// 0x000000014083ED80
void sub_000000014083ED80(Registry_140539530* pRegistry)
{
    PoolArrays_14083ED80* pPool = reinterpret_cast<PoolArrays_14083ED80*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x5000);
    Reserve_14083ED80(&pPool->tComponents, 0x5000);
}
