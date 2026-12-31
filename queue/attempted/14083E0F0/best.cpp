struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Registry_14066C7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
inline void* Allocate_14066C7B0(unsigned long long nSize, unsigned long long nAlignment)
{
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(Registry_14066C7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, nAlignment);
}

struct Element_1407C7FE0
{
    unsigned long long a[17];
};
// Copies the elements of [pFirst, pLast) to pDest and returns the end of the copy. The body is written here because the
// function below keeps the new block in a register that this one leaves alone. Its source is the one already matched.
// 0x00000001407C8930
static __declspec(noinline) Element_1407C7FE0* sub_00000001407C8930(const Element_1407C7FE0* pFirst, const Element_1407C7FE0* pLast, Element_1407C7FE0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
struct Vector_1407C7FE0
{
    Element_1407C7FE0* pBegin;          // 0x00
    Element_1407C7FE0* pEnd;            // 0x08
    Element_1407C7FE0* pCapacity;       // 0x10

    void ChangeArray(Element_1407C7FE0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001407C7FE0
};
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* pIds, unsigned long long nCount);   // 0x0000000140534580
struct Pool_1404CC7E0
{
    char _unk0x00[0x20];
    char aIds[0x18];                    // 0x20
    Vector_1407C7FE0 tItems;     // 0x38
};
struct Owner_14083E0F0;
Pool_1404CC7E0* sub_00000001404CC7E0(Owner_14083E0F0* pOwner);   // 0x00000001404CC7E0

inline void Reserve_14083E0F0(Vector_1407C7FE0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1407C7FE0* pNew = (Element_1407C7FE0*)Allocate_14066C7B0(nCount * sizeof(Element_1407C7FE0), 8);
        sub_00000001407C8930(pVector->pBegin, pVector->pEnd, pNew);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Makes room for 0x400 components of one kind: their entity ids, then the components themselves.
// 0x000000014083E0F0
void sub_000000014083E0F0(Owner_14083E0F0* pOwner)
{
    Pool_1404CC7E0* pPool = sub_00000001404CC7E0(pOwner);
    sub_0000000140534580((Vector_140534580*)pPool->aIds, 0x400);
    Reserve_14083E0F0(&pPool->tItems, 0x400);
}
