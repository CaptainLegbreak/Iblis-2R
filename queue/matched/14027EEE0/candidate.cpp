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

struct Element_14027F5D0
{
    char aData[0xD0];

    Element_14027F5D0(Element_14027F5D0&& tOther);   // 0x000000014027F5D0
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14027EEE0
{
    Element_14027F5D0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14027EEE0
{
    Element_14027F5D0* p;
    MoveIterator_14027EEE0(Element_14027F5D0* pItem) : p(pItem) {}
    Element_14027F5D0&& operator*() const { return (Element_14027F5D0&&)*p; }
    MoveIterator_14027EEE0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14027EEE0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14027EEE0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14027EEE0 tBegin, MoveIterator_14027EEE0 tEnd, Element_14027F5D0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14027F5D0(*tBegin);
}

inline void Assign(Array_14027EEE0* pThis, MoveIterator_14027EEE0 tBegin, MoveIterator_14027EEE0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14027F5D0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14027F5D0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014027EEE0
void sub_000000014027EEE0(Array_14027EEE0* pThis, Array_14027EEE0* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Assign(pThis, MoveIterator_14027EEE0(pOther->pData), MoveIterator_14027EEE0(pOther->pData + pOther->nSize));
}
