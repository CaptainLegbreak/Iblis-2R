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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14024C960
{
    int aData[53];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14024C960
{
    Element_14024C960* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14024C960
{
    Element_14024C960* p;
    MoveIterator_14024C960(Element_14024C960* pItem) : p(pItem) {}
    Element_14024C960&& operator*() const { return (Element_14024C960&&)*p; }
    MoveIterator_14024C960& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14024C960& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14024C960& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14024C960 tBegin, MoveIterator_14024C960 tEnd, Element_14024C960* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14024C960(*tBegin);
}

inline void Assign(Array_14024C960* pThis, MoveIterator_14024C960 tBegin, MoveIterator_14024C960 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14024C960*)pfnAlloc(pAllocator, nCount * sizeof(Element_14024C960), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014024C960
void sub_000000014024C960(Array_14024C960* pThis, Array_14024C960* pOther)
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
    Assign(pThis, MoveIterator_14024C960(pOther->pData), MoveIterator_14024C960(pOther->pData + pOther->nSize));
}
