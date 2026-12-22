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

struct Material_1408F88A0
{
    char aData[0x70];

    Material_1408F88A0(Material_1408F88A0&& tOther);   // 0x00000001408F88A0
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1401B05F0
{
    Material_1408F88A0* pData;          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1401B05F0
{
    Material_1408F88A0* p;
    MoveIterator_1401B05F0(Material_1408F88A0* pItem) : p(pItem) {}
    Material_1408F88A0&& operator*() const { return (Material_1408F88A0&&)*p; }
    MoveIterator_1401B05F0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1401B05F0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1401B05F0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1401B05F0 tBegin, MoveIterator_1401B05F0 tEnd, Material_1408F88A0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Material_1408F88A0(*tBegin);
}

inline void Assign(Array_1401B05F0* pThis, MoveIterator_1401B05F0 tBegin, MoveIterator_1401B05F0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Material_1408F88A0*)pfnAlloc(pAllocator, nCount * sizeof(Material_1408F88A0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001401B05F0
void sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther)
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
    Assign(pThis, MoveIterator_1401B05F0(pOther->pData), MoveIterator_1401B05F0(pOther->pData + pOther->nSize));
}
