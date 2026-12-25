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

typedef unsigned long long Element_14027F790;

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14027F790
{
    Element_14027F790* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        unsigned long long nTagged;         // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
};

struct MoveIterator_14027F790
{
    Element_14027F790* p;
    MoveIterator_14027F790(Element_14027F790* pItem) : p(pItem) {}
    Element_14027F790&& operator*() const { return (Element_14027F790&&)*p; }
    MoveIterator_14027F790& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14027F790& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14027F790& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14027F790 tBegin, MoveIterator_14027F790 tEnd, Element_14027F790* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14027F790(*tBegin);
}

inline void Assign(Array_14027F790* pThis, MoveIterator_14027F790 tBegin, MoveIterator_14027F790 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14027F790*)pfnAlloc(pAllocator, nCount * sizeof(Element_14027F790), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// An array with room for six elements in itself.
struct SmallArray_14027F790 : Array_14027F790
{
    Element_14027F790 aLocal[6];            // 0x18

    SmallArray_14027F790(SmallArray_14027F790&& tOther)
    {
        nSize = 0;
        pData = aLocal;
        nTagged = 0x8000000000000006;
        MoveIterator_14027F790 tBegin(tOther.pData);
        Element_14027F790*& pItems = tBegin.p;
        if (!tOther.bNotOwned)
        {
            bNotOwned = 0;
            pData = pItems;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            tOther.nCapacity = 0;
        }
        else
            Assign(this, MoveIterator_14027F790(pItems), MoveIterator_14027F790(pItems + tOther.nSize));
    }
};

struct Object_14027F790
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    int n04;                                // 0x04
    int n08;                                // 0x08
    SmallArray_14027F790 tItems;            // 0x10

    Object_14027F790(Object_14027F790&& tOther);
};

// The move constructor: takes the other object's array storage when it owns it, or moves the elements over.
// 0x000000014027F790
Object_14027F790::Object_14027F790(Object_14027F790&& tOther) = default;
