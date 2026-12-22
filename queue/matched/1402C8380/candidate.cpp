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

struct Element_1402C8A70
{
    char aData[0xE0];

    Element_1402C8A70(Element_1402C8A70&& tOther);   // 0x00000001402C8A70
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1402C8380
{
    Element_1402C8A70* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1402C8380
{
    Element_1402C8A70* p;
    MoveIterator_1402C8380(Element_1402C8A70* pItem) : p(pItem) {}
    Element_1402C8A70&& operator*() const { return (Element_1402C8A70&&)*p; }
    MoveIterator_1402C8380& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1402C8380& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1402C8380& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1402C8380 tBegin, MoveIterator_1402C8380 tEnd, Element_1402C8A70* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1402C8A70(*tBegin);
}

inline void Assign(Array_1402C8380* pThis, MoveIterator_1402C8380 tBegin, MoveIterator_1402C8380 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1402C8A70*)pfnAlloc(pAllocator, nCount * sizeof(Element_1402C8A70), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001402C8380
void sub_00000001402C8380(Array_1402C8380* pThis, Array_1402C8380* pOther)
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
    Assign(pThis, MoveIterator_1402C8380(pOther->pData), MoveIterator_1402C8380(pOther->pData + pOther->nSize));
}
