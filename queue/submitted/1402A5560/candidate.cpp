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

struct Element_1402A5560 { int aData[11]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1402A5560
{
    Element_1402A5560* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1402A5560(Array_1402A5560&& tOther);
};

struct MoveIterator_1402A5560
{
    Element_1402A5560* p;
    MoveIterator_1402A5560(Element_1402A5560* pItem) : p(pItem) {}
    Element_1402A5560&& operator*() const { return (Element_1402A5560&&)*p; }
    MoveIterator_1402A5560& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1402A5560& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1402A5560& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1402A5560 tBegin, MoveIterator_1402A5560 tEnd, Element_1402A5560* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1402A5560(*tBegin);
}

inline void Assign(Array_1402A5560* pThis, MoveIterator_1402A5560 tBegin, MoveIterator_1402A5560 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1402A5560*)pfnAlloc(pAllocator, nCount * sizeof(Element_1402A5560), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001402A5560
Array_1402A5560::Array_1402A5560(Array_1402A5560&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_1402A5560* pItems = tOther.pData;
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
        Assign(this, MoveIterator_1402A5560(pItems), MoveIterator_1402A5560(pItems + tOther.nSize));
}
