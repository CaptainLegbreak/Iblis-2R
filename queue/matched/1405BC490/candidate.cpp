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

struct Element_1405BC490
{
    int nKey;                               // 0x00
    struct { void* a[2]; } tValue;          // 0x08

    Element_1405BC490(Element_1405BC490&& o) : nKey(o.nKey), tValue(o.tValue) {}
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405BC490
{
    Element_1405BC490* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1405BC490(Array_1405BC490&& tOther);
};

struct MoveIterator_1405BC490
{
    Element_1405BC490* p;
    MoveIterator_1405BC490(Element_1405BC490* pItem) : p(pItem) {}
    Element_1405BC490&& operator*() const { return (Element_1405BC490&&)*p; }
    MoveIterator_1405BC490& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1405BC490& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1405BC490& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1405BC490 tBegin, MoveIterator_1405BC490 tEnd, Element_1405BC490* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1405BC490(*tBegin);
}

inline void Assign(Array_1405BC490* pThis, MoveIterator_1405BC490 tBegin, MoveIterator_1405BC490 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1405BC490*)pfnAlloc(pAllocator, nCount * sizeof(Element_1405BC490), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001405BC490
Array_1405BC490::Array_1405BC490(Array_1405BC490&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_1405BC490* pItems = tOther.pData;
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
        Assign(this, MoveIterator_1405BC490(pItems), MoveIterator_1405BC490(pItems + tOther.nSize));
}
