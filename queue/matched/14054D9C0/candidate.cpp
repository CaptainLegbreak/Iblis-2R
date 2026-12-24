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

struct Element_14054D9C0
{
    int nKey;                               // 0x00
    struct { void* a[2]; } tValue;          // 0x08

    Element_14054D9C0(Element_14054D9C0&& o) : nKey(o.nKey), tValue(o.tValue) {}
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14054D9C0
{
    Element_14054D9C0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14054D9C0(Array_14054D9C0&& tOther);
};

struct MoveIterator_14054D9C0
{
    Element_14054D9C0* p;
    MoveIterator_14054D9C0(Element_14054D9C0* pItem) : p(pItem) {}
    Element_14054D9C0&& operator*() const { return (Element_14054D9C0&&)*p; }
    MoveIterator_14054D9C0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14054D9C0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14054D9C0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14054D9C0 tBegin, MoveIterator_14054D9C0 tEnd, Element_14054D9C0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14054D9C0(*tBegin);
}

inline void Assign(Array_14054D9C0* pThis, MoveIterator_14054D9C0 tBegin, MoveIterator_14054D9C0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14054D9C0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14054D9C0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014054D9C0
Array_14054D9C0::Array_14054D9C0(Array_14054D9C0&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_14054D9C0* pItems = tOther.pData;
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
        Assign(this, MoveIterator_14054D9C0(pItems), MoveIterator_14054D9C0(pItems + tOther.nSize));
}
