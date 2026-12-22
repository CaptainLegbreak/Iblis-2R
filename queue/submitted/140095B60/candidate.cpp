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

struct D2MovableRecordStrc
{
    char aData[0x108];

    D2MovableRecordStrc(D2MovableRecordStrc&& tOther);   // 0x0000000140096E20
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140095B60
{
    D2MovableRecordStrc* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140095B60
{
    D2MovableRecordStrc* p;
    MoveIterator_140095B60(D2MovableRecordStrc* pItem) : p(pItem) {}
    D2MovableRecordStrc&& operator*() const { return (D2MovableRecordStrc&&)*p; }
    MoveIterator_140095B60& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140095B60& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140095B60& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140095B60 tBegin, MoveIterator_140095B60 tEnd, D2MovableRecordStrc* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) D2MovableRecordStrc(*tBegin);
}

inline void Assign(Array_140095B60* pThis, MoveIterator_140095B60 tBegin, MoveIterator_140095B60 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (D2MovableRecordStrc*)pfnAlloc(pAllocator, nCount * sizeof(D2MovableRecordStrc), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140095B60
void sub_0000000140095B60(Array_140095B60* pThis, Array_140095B60* pOther)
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
    Assign(pThis, MoveIterator_140095B60(pOther->pData), MoveIterator_140095B60(pOther->pData + pOther->nSize));
}
