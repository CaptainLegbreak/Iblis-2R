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

#include <atomic>

struct Resource_1408869A0
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nUses;                 // 0xC4
};

struct Element_1405101F0
{
    void* p00;                              // 0x00
    Resource_1408869A0* pResource;          // 0x08

    Element_1405101F0(const Element_1405101F0& tOther) : p00(tOther.p00), pResource(tOther.pResource)
    {
        if (pResource)
            pResource->nUses.fetch_add(1);
    }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405101F0
{
    Element_1405101F0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1405101F0
{
    Element_1405101F0* p;
    MoveIterator_1405101F0(Element_1405101F0* pItem) : p(pItem) {}
    Element_1405101F0&& operator*() const { return (Element_1405101F0&&)*p; }
    MoveIterator_1405101F0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1405101F0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1405101F0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1405101F0 tBegin, MoveIterator_1405101F0 tEnd, Element_1405101F0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1405101F0(*tBegin);
}

inline void Assign(Array_1405101F0* pThis, MoveIterator_1405101F0 tBegin, MoveIterator_1405101F0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1405101F0*)pfnAlloc(pAllocator, nCount * sizeof(Element_1405101F0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001405101F0
void sub_00000001405101F0(Array_1405101F0* pThis, Array_1405101F0* pOther)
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
    Assign(pThis, MoveIterator_1405101F0(pOther->pData), MoveIterator_1405101F0(pOther->pData + pOther->nSize));
}
