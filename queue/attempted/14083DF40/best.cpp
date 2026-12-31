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

struct Element_1408464D0
{
    int aValues[27];
};
// Copies the elements of [pFirst, pLast) to pDest and returns the end of the copy. The body is written here because the
// function below keeps the new block in a register that this one leaves alone. Its source is the one already matched.
// 0x000000014084E560
static __declspec(noinline) Element_1408464D0* sub_000000014084E560(const Element_1408464D0* pFirst, const Element_1408464D0* pLast, Element_1408464D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
struct Vector_1408464D0
{
    Element_1408464D0* pBegin;          // 0x00
    Element_1408464D0* pEnd;            // 0x08
    Element_1408464D0* pCapacity;       // 0x10

    void ChangeArray(Element_1408464D0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408464D0
};
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* pIds, unsigned long long nCount);   // 0x0000000140534580
struct Pool_14053A3A0
{
    char _unk0x00[0x20];
    char aIds[0x18];                    // 0x20
    Vector_1408464D0 tItems;     // 0x38
};
struct Owner_14083DF40;
Pool_14053A3A0* sub_000000014053A3A0(Owner_14083DF40* pOwner);   // 0x000000014053A3A0

inline void Reserve_14083DF40(Vector_1408464D0* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1408464D0* pNew = (Element_1408464D0*)Allocate_14066C7B0(nCount * sizeof(Element_1408464D0), 4);
        sub_000000014084E560(pVector->pBegin, pVector->pEnd, pNew);
        pVector->ChangeArray(pNew, nSize, nCount);
    }
}

// Makes room for 0x100 components of one kind: their entity ids, then the components themselves.
// 0x000000014083DF40
void sub_000000014083DF40(Owner_14083DF40* pOwner)
{
    Pool_14053A3A0* pPool = sub_000000014053A3A0(pOwner);
    sub_0000000140534580((Vector_140534580*)pPool->aIds, 0x100);
    Reserve_14083DF40(&pPool->tItems, 0x100);
}
