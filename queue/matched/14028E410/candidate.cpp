// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* aSlots10[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14028E410
{
    int aData[9];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14028E410
{
    Element_14028E410* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

inline void CopyRange(Element_14028E410* pBegin, Element_14028E410* pEnd, Element_14028E410* pDest)
{
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        new (pDest) Element_14028E410((Element_14028E410&&)*pBegin);
}
inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// Gives back the storage the array does not use: moves the elements into storage of exactly their number, or frees it.
// 0x000000014028E410
void sub_000000014028E410(Array_14028E410* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            // non-original: the slot is read into a local first, which is the order the original loads it in
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            Element_14028E410* pNew = (Element_14028E410*)pfnAlloc(pAllocator, nCount * sizeof(Element_14028E410), 16);
            CopyRange(pThis->pData, pThis->pData + pThis->nSize, pNew);
            if (!pThis->bNotOwned)
                FreeMemory(pThis->pData);
            pThis->pData = pNew;
            pThis->bNotOwned = 0;
            pThis->nCapacity = pThis->nSize;
        }
        else
        {
            if (!pThis->bNotOwned) FreeMemory(pThis->pData);
            pThis->pData = nullptr;
            pThis->nCapacity = 0;
        }
    }
}
