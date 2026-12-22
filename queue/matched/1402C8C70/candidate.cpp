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

typedef unsigned long long Element_1402C8C70;

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1402C8C70
{
    Element_1402C8C70* pData;           // 0x00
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

struct MoveIterator_1402C8C70
{
    Element_1402C8C70* p;
    MoveIterator_1402C8C70(Element_1402C8C70* pItem) : p(pItem) {}
    Element_1402C8C70&& operator*() const { return (Element_1402C8C70&&)*p; }
    MoveIterator_1402C8C70& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1402C8C70& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1402C8C70& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1402C8C70 tBegin, MoveIterator_1402C8C70 tEnd, Element_1402C8C70* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1402C8C70(*tBegin);
}

inline void Assign(Array_1402C8C70* pThis, MoveIterator_1402C8C70 tBegin, MoveIterator_1402C8C70 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1402C8C70*)pfnAlloc(pAllocator, nCount * sizeof(Element_1402C8C70), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// An array with room for six elements in itself.
struct SmallArray_1402C8C70 : Array_1402C8C70
{
    Element_1402C8C70 aLocal[6];            // 0x18

    SmallArray_1402C8C70(SmallArray_1402C8C70&& tOther)
    {
        nSize = 0;
        pData = aLocal;
        nTagged = 0x8000000000000006;
        MoveIterator_1402C8C70 tBegin(tOther.pData);
        Element_1402C8C70*& pItems = tBegin.p;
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
            Assign(this, MoveIterator_1402C8C70(pItems), MoveIterator_1402C8C70(pItems + tOther.nSize));
    }
};

struct Object_1402C8C70
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    int n04;                                // 0x04
    SmallArray_1402C8C70 tItems;            // 0x08

    Object_1402C8C70(Object_1402C8C70&& tOther);
};

// The move constructor: takes the other object's array storage when it owns it, or moves the elements over.
// 0x00000001402C8C70
Object_1402C8C70::Object_1402C8C70(Object_1402C8C70&& tOther) = default;
