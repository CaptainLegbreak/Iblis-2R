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

struct Element_140846450
{
    char aData[0xA0];
};
// Copies the elements of [pFirst, pLast) to pDest and returns the end of the copy. The body is written here because the
// function below keeps the new block in a register that this one leaves alone. Its source is the one already matched.
// 0x000000014084E4D0
static __declspec(noinline) Element_140846450* sub_000000014084E4D0(Element_140846450* pFirst, Element_140846450* pLast, Element_140846450* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
struct Vector_140846450
{
    Element_140846450* pBegin;          // 0x00
    Element_140846450* pEnd;            // 0x08
    Element_140846450* pCapacity;       // 0x10

};
void sub_0000000140846450(Vector_140846450* pVector, Element_140846450* pData, unsigned long long nCount, unsigned long long nCapacity);   // 0x0000000140846450
struct Vector_140534580;
void sub_0000000140534580(Vector_140534580* pIds, unsigned long long nCount);   // 0x0000000140534580
struct Pool_140524380
{
    char _unk0x00[0x20];
    char aIds[0x18];                    // 0x20
    Vector_140846450 tItems;     // 0x38
};
struct Owner_14083D9E0;
Pool_140524380* sub_0000000140524380(Owner_14083D9E0* pOwner);   // 0x0000000140524380

inline void Reserve_14083D9E0(Vector_140846450* pVector, unsigned long long nCount)
{
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < nCount)
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140846450* pNew = (Element_140846450*)Allocate_14066C7B0(nCount * sizeof(Element_140846450), 4);
        sub_000000014084E4D0(pVector->pBegin, pVector->pEnd, pNew);
        sub_0000000140846450(pVector, pNew, nSize, nCount);
    }
}

// Makes room for 0x400 components of one kind: their entity ids, then the components themselves.
// 0x000000014083D9E0
void sub_000000014083D9E0(Owner_14083D9E0* pOwner)
{
    Pool_140524380* pPool = sub_0000000140524380(pOwner);
    sub_0000000140534580((Vector_140534580*)pPool->aIds, 0x400);
    Reserve_14083D9E0(&pPool->tItems, 0x400);
}
