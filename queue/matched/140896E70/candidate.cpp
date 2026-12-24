// Frees a vector of 24-byte elements that each hold a weak reference: drops every weak count, frees the storage
// and empties the vector.

#include <intrin.h>

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct RefCount_140896E70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C
};

struct Element_140896E70
{
    void* pObject;                   // 0x00
    RefCount_140896E70* pRefCount;   // 0x08
    void* p10;                       // 0x10
};

struct Vector_140896E70
{
    Element_140896E70* pBegin;      // 0x00
    Element_140896E70* pEnd;        // 0x08
    Element_140896E70* pCapacity;   // 0x10
};

inline void DestroyRange_140896E70(Element_140896E70* pFirst, Element_140896E70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        RefCount_140896E70* pRefCount = pFirst->pRefCount;
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
}

// 0x0000000140896E70
void sub_0000000140896E70(Vector_140896E70* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140896E70(pVector->pBegin, pVector->pEnd);
        Element_140896E70* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
