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
inline void* Allocate_14083D770(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1407C89B0
{
    char aData[0x128];
};
struct Vector_1407C89B0
{
    Element_1407C89B0* pBegin;                // 0x00
    Element_1407C89B0* pEnd;                  // 0x08
    Element_1407C89B0* pCapacity;             // 0x10

    void ChangeArray(Element_1407C89B0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001407C89B0
};

struct Element_1407C8A40;
struct Record;
void sub_00000001407C8A40(void* pUnused, const Record* pFirst, const Record* pLast, Record* pDest);   // 0x00000001407C8A40

struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

struct Pool_140695D60;
struct PoolVector_140173C70
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Registry_140695D60
{
    PoolVector_140173C70 tPools;           // 0x00

    Pool_140695D60& Assure();   // 0x0000000140695D60
};

// The parts of the component's pool reserved here: the entity array and the component array.
struct PoolArrays_14083D770
{
    char unk0x00[0x20];
    char aEntities[0x18];                   // 0x20
    Vector_1407C89B0 tComponents;           // 0x38
};

inline void Reserve_14083D770(Vector_1407C89B0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1407C89B0* pNew = (Element_1407C89B0*)Allocate_14083D770(nCount * sizeof(Element_1407C89B0), 8);
        // the callee never reads its first argument; the value here is inferred from the register choice alone
        sub_00000001407C8A40((void*)8, (const Record*)((const Element_1407C8A40*)pVector->pBegin), (const Record*)((const Element_1407C8A40*)pVector->pEnd), (Record*)((Element_1407C8A40*)pNew));
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 components in the pool's entity and component arrays.
// 0x000000014083D770
void sub_000000014083D770(Registry_140695D60* pRegistry)
{
    PoolArrays_14083D770* pPool = reinterpret_cast<PoolArrays_14083D770*>(&pRegistry->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aEntities, 0x400);
    Reserve_14083D770(&pPool->tComponents, 0x400);
}
