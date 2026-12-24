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

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

// A callable of up to 32 bytes held in place; 0x1400660D0 moves it over.
struct Element_14005FBB0
{
    unsigned long long aData[5];

    Element_14005FBB0(Element_14005FBB0&& tOther) { sub_00000001400660D0(aData, tOther.aData); }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14005FBB0
{
    Element_14005FBB0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14005FBB0(Array_14005FBB0&& tOther);
};

struct MoveIterator_14005FBB0
{
    Element_14005FBB0* p;
    MoveIterator_14005FBB0(Element_14005FBB0* pItem) : p(pItem) {}
    Element_14005FBB0&& operator*() const { return (Element_14005FBB0&&)*p; }
    MoveIterator_14005FBB0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14005FBB0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14005FBB0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14005FBB0 tBegin, MoveIterator_14005FBB0 tEnd, Element_14005FBB0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14005FBB0(*tBegin);
}

inline void Assign(Array_14005FBB0* pThis, MoveIterator_14005FBB0 tBegin, MoveIterator_14005FBB0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14005FBB0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14005FBB0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014005FBB0
Array_14005FBB0::Array_14005FBB0(Array_14005FBB0&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Element_14005FBB0* pItems = tOther.pData;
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
        Assign(this, MoveIterator_14005FBB0(pItems), MoveIterator_14005FBB0(pItems + tOther.nSize));
}
