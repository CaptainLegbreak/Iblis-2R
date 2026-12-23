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

struct Element_140327030 { void* a; void* b; Element_140327030(Element_140327030&& o) : a(o.a), b(o.b) { o.a = nullptr; o.b = nullptr; } };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140327030
{
    Element_140327030* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140327030(Array_140327030&& tOther);
};

struct MoveIterator_140327030
{
    Element_140327030* p;
    MoveIterator_140327030(Element_140327030* pItem) : p(pItem) {}
    Element_140327030&& operator*() const { return (Element_140327030&&)*p; }
    MoveIterator_140327030& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140327030& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140327030& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140327030 tBegin, MoveIterator_140327030 tEnd, Element_140327030* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140327030(*tBegin);
}

inline void Assign(Array_140327030* pThis, MoveIterator_140327030 tBegin, MoveIterator_140327030 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140327030*)pfnAlloc(pAllocator, nCount * sizeof(Element_140327030), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x0000000140327030
Array_140327030::Array_140327030(Array_140327030&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_140327030* pItems = tOther.pData;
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
        Assign(this, MoveIterator_140327030(pItems), MoveIterator_140327030(pItems + tOther.nSize));
}
