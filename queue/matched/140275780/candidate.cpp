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

struct Element_140275780
{
    short aData[0x87];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140275780
{
    Element_140275780* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140275780
{
    Element_140275780* p;
    MoveIterator_140275780(Element_140275780* pItem) : p(pItem) {}
    Element_140275780&& operator*() const { return (Element_140275780&&)*p; }
    MoveIterator_140275780& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140275780& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140275780& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140275780 tBegin, MoveIterator_140275780 tEnd, Element_140275780* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140275780(*tBegin);
}

inline void Assign(Array_140275780* pThis, MoveIterator_140275780 tBegin, MoveIterator_140275780 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140275780*)pfnAlloc(pAllocator, nCount * sizeof(Element_140275780), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140275780
void sub_0000000140275780(Array_140275780* pThis, Array_140275780* pOther)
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
    Assign(pThis, MoveIterator_140275780(pOther->pData), MoveIterator_140275780(pOther->pData + pOther->nSize));
}
