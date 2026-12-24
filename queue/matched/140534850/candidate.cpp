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

struct Inner_1404B0A80
{
    char aData[0x58];

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140534850
{
    Inner_1404B0A80* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140534850
{
    Inner_1404B0A80* p;
    MoveIterator_140534850(Inner_1404B0A80* pItem) : p(pItem) {}
    Inner_1404B0A80&& operator*() const { return (Inner_1404B0A80&&)*p; }
    MoveIterator_140534850& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140534850& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140534850& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140534850 tBegin, MoveIterator_140534850 tEnd, Inner_1404B0A80* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Inner_1404B0A80(*tBegin);
}

inline void Assign(Array_140534850* pThis, MoveIterator_140534850 tBegin, MoveIterator_140534850 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Inner_1404B0A80*)pfnAlloc(pAllocator, nCount * sizeof(Inner_1404B0A80), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140534850
void sub_0000000140534850(Array_140534850* pThis, Array_140534850* pOther)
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
    Assign(pThis, MoveIterator_140534850(pOther->pData), MoveIterator_140534850(pOther->pData + pOther->nSize));
}
