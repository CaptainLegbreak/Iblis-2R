struct IAllocator_140AB64D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Container_140AB63A0
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Pair_140AB63A0
{
    unsigned long long a[2];
};

struct Object_140AB63A0
{
    Pair_140AB63A0 tHead;        // 0x00
    void* p10;                   // 0x10
    Container_140AB63A0 tItems;  // 0x18
};

Object_140AB63A0* sub_0000000140AB6800(Object_140AB63A0* pDest, Object_140AB63A0* pFrom, unsigned int nCount);   // 0x0000000140AB6800

// The items container's storage: its allocator and data.
struct ItemsView_140AB64D0
{
    IAllocator_140AB64D0* pAllocator;       // 0x00
    void* pData;                            // 0x08
};

struct Array_140AB64D0
{
    IAllocator_140AB64D0* pAllocator;       // 0x00
    Object_140AB63A0* pData;                // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline void Destroy(Object_140AB63A0* pObject)
{
    ItemsView_140AB64D0* pItems = reinterpret_cast<ItemsView_140AB64D0*>(&pObject->tItems);
    pItems->pAllocator->Free(pItems->pData);
}

inline void Reallocate(Array_140AB64D0* pArray, unsigned long long nCapacity)
{
    Object_140AB63A0* pData = sub_0000000140AB6800(
        (Object_140AB63A0*)pArray->pAllocator->Allocate(nCapacity * sizeof(Object_140AB63A0), 8),
        pArray->pData, pArray->nSize);
    unsigned int nCount = pArray->nSize;
    Object_140AB63A0* pOld = pArray->pData;
    for (unsigned int i = 0; i < nCount; ++i)
        Destroy(&pOld[i]);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = (unsigned int)nCapacity;
}

// Grows the array's storage to hold at least nMinCapacity objects, by half again at least and never below 8,
// moving the objects across and destroying the old ones.
// 0x0000000140AB64D0
void sub_0000000140AB64D0(Array_140AB64D0* pArray, unsigned int nMinCapacity)
{
    unsigned int nOld = pArray->nCapacity;
    if (nMinCapacity > nOld)
    {
        unsigned int nGrown = nOld + (nOld >> 1);
        unsigned int nMin = 8;
        const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
        Reallocate(pArray, nWanted < nMin ? nMin : nWanted);
    }
}
