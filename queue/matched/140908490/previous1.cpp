// Frees a vector of 24-byte elements that each hold a weak reference: drops every weak count, frees the storage
// and empties the vector.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct RefCount_140908490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C
};

struct Element_140908490
{
    void* pObject;                   // 0x00
    RefCount_140908490* pRefCount;   // 0x08
    void* p10;                       // 0x10
};

struct Vector_140908490
{
    Element_140908490* pBegin;      // 0x00
    Element_140908490* pEnd;        // 0x08
    Element_140908490* pCapacity;   // 0x10
};

inline void DestroyRange_140908490(Element_140908490* pFirst, Element_140908490* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        RefCount_140908490* pRefCount = pFirst->pRefCount;
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
}

// 0x0000000140908490
void sub_0000000140908490(Vector_140908490* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140908490(pVector->pBegin, pVector->pEnd);
        Element_140908490* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
