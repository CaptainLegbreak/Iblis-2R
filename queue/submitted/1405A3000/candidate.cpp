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

struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct __declspec(align(16)) Matrix_1405A3000 { float a[16]; };

struct Element_1405A3000
{
    int n00;                                // 0x00
    Matrix_1405A3000 tMatrix;               // 0x10
    Inner_14051EDB0 tName;                  // 0x50
    unsigned long long nA8;                 // 0xA8
    int nB0;                                // 0xB0

    Element_1405A3000(Element_1405A3000&& t) = default;
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405A3000
{
    Element_1405A3000* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1405A3000
{
    Element_1405A3000* p;
    MoveIterator_1405A3000(Element_1405A3000* pItem) : p(pItem) {}
    Element_1405A3000&& operator*() const { return (Element_1405A3000&&)*p; }
    MoveIterator_1405A3000& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1405A3000& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1405A3000& t) const { return p - t.p; }
};
inline void CopyRange(MoveIterator_1405A3000 tBegin, MoveIterator_1405A3000 tEnd, Element_1405A3000* pDest)
{
    for (; tBegin != tEnd; ++tBegin, ++pDest)
        new (pDest) Element_1405A3000(*tBegin);
}
inline void Assign(Array_1405A3000* pThis, MoveIterator_1405A3000 tBegin, MoveIterator_1405A3000 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1405A3000*)pfnAlloc(pAllocator, nCount * sizeof(Element_1405A3000), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}
// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001405A3000
void sub_00000001405A3000(Array_1405A3000* pThis, Array_1405A3000* pOther)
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
    Assign(pThis, MoveIterator_1405A3000(pOther->pData), MoveIterator_1405A3000(pOther->pData + pOther->nSize));
}
