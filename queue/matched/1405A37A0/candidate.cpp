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

struct Record_1405C0CF0
{
    char aData[0x138];

    Record_1405C0CF0(Record_1405C0CF0&& tOther);   // 0x00000001405C0CF0
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405A37A0
{
    Record_1405C0CF0* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1405A37A0
{
    Record_1405C0CF0* p;
    MoveIterator_1405A37A0(Record_1405C0CF0* pItem) : p(pItem) {}
    Record_1405C0CF0&& operator*() const { return (Record_1405C0CF0&&)*p; }
    MoveIterator_1405A37A0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1405A37A0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1405A37A0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1405A37A0 tBegin, MoveIterator_1405A37A0 tEnd, Record_1405C0CF0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Record_1405C0CF0(*tBegin);
}

inline void Assign(Array_1405A37A0* pThis, MoveIterator_1405A37A0 tBegin, MoveIterator_1405A37A0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Record_1405C0CF0*)pfnAlloc(pAllocator, nCount * sizeof(Record_1405C0CF0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001405A37A0
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther)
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
    Assign(pThis, MoveIterator_1405A37A0(pOther->pData), MoveIterator_1405A37A0(pOther->pData + pOther->nSize));
}
