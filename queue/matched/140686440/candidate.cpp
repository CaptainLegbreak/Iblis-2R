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

struct String_14025D300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Values_140686440 { int a[5]; };

struct Element_140686440
{
    String_14025D300 tName;                 // 0x00
    int nB8;                                // 0xB8
    Values_140686440 tValues;               // 0xBC
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140686440
{
    Element_140686440* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140686440
{
    Element_140686440* p;
    MoveIterator_140686440(Element_140686440* pItem) : p(pItem) {}
    Element_140686440&& operator*() const { return (Element_140686440&&)*p; }
    MoveIterator_140686440& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140686440& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140686440& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140686440 tBegin, MoveIterator_140686440 tEnd, Element_140686440* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140686440(*tBegin);
}

inline void Assign(Array_140686440* pThis, MoveIterator_140686440 tBegin, MoveIterator_140686440 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140686440*)pfnAlloc(pAllocator, nCount * sizeof(Element_140686440), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
struct Element_140685E70;

// 0x0000000140686440
void sub_0000000140686440(Element_140685E70* pArg1, const Element_140685E70* pArg2)
{
    Array_140686440* pThis = (Array_140686440*)pArg1;
    Array_140686440* pOther = (Array_140686440*)pArg2;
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
    Assign(pThis, MoveIterator_140686440(pOther->pData), MoveIterator_140686440(pOther->pData + pOther->nSize));
}
