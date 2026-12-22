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

struct Element_140268D70 { int aData[18]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140268D70
{
    Element_140268D70* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140268D70(Array_140268D70&& tOther);
};

struct MoveIterator_140268D70
{
    Element_140268D70* p;
    MoveIterator_140268D70(Element_140268D70* pItem) : p(pItem) {}
    Element_140268D70&& operator*() const { return (Element_140268D70&&)*p; }
    MoveIterator_140268D70& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140268D70& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140268D70& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140268D70 tBegin, MoveIterator_140268D70 tEnd, Element_140268D70* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140268D70(*tBegin);
}

inline void Assign(Array_140268D70* pThis, MoveIterator_140268D70 tBegin, MoveIterator_140268D70 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140268D70*)pfnAlloc(pAllocator, nCount * sizeof(Element_140268D70), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x0000000140268D70
Array_140268D70::Array_140268D70(Array_140268D70&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_140268D70* pItems = tOther.pData;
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
        Assign(this, MoveIterator_140268D70(pItems), MoveIterator_140268D70(pItems + tOther.nSize));
}
