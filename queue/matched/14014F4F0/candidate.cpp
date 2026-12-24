// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14014F4F0 { int aData[4]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14014F4F0
{
    Element_14014F4F0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14014F4F0(Array_14014F4F0&& tOther);
};

struct MoveIterator_14014F4F0
{
    Element_14014F4F0* p;
    MoveIterator_14014F4F0(Element_14014F4F0* pItem) : p(pItem) {}
    Element_14014F4F0&& operator*() const { return (Element_14014F4F0&&)*p; }
    MoveIterator_14014F4F0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14014F4F0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14014F4F0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14014F4F0 tBegin, MoveIterator_14014F4F0 tEnd, Element_14014F4F0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14014F4F0(*tBegin);
}

inline void Assign(Array_14014F4F0* pThis, MoveIterator_14014F4F0 tBegin, MoveIterator_14014F4F0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14014F4F0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14014F4F0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014014F4F0
Array_14014F4F0::Array_14014F4F0(Array_14014F4F0&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_14014F4F0* pItemsLocal = tOther.pData;
    Element_14014F4F0*& pItems = pItemsLocal;
    if (!tOther.bNotOwned)
    {
        pData = pItems;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
        Assign(this, MoveIterator_14014F4F0(pItems), MoveIterator_14014F4F0(pItems + tOther.nSize));
}
