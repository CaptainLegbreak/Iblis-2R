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

struct Record_140552280
{
    char aData[0x138];

    Record_140552280(Record_140552280&& tOther);   // 0x0000000140552280
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140534E70
{
    Record_140552280* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140534E70
{
    Record_140552280* p;
    MoveIterator_140534E70(Record_140552280* pItem) : p(pItem) {}
    Record_140552280&& operator*() const { return (Record_140552280&&)*p; }
    MoveIterator_140534E70& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140534E70& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140534E70& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140534E70 tBegin, MoveIterator_140534E70 tEnd, Record_140552280* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Record_140552280(*tBegin);
}

inline void Assign(Array_140534E70* pThis, MoveIterator_140534E70 tBegin, MoveIterator_140534E70 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Record_140552280*)pfnAlloc(pAllocator, nCount * sizeof(Record_140552280), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140534E70
void sub_0000000140534E70(Array_140534E70* pThis, Array_140534E70* pOther)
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
    Assign(pThis, MoveIterator_140534E70(pOther->pData), MoveIterator_140534E70(pOther->pData + pOther->nSize));
}
