#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An owning pointer: moving it leaves the source empty.
struct Element_1413ACC80
{
    void* p;

    Element_1413ACC80(Element_1413ACC80&& other) : p(other.p) { other.p = nullptr; }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1413ACC80
{
    Element_1413ACC80* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1413ACC80
{
    Element_1413ACC80* p;
    MoveIterator_1413ACC80(Element_1413ACC80* pItem) : p(pItem) {}
    Element_1413ACC80&& operator*() const { return (Element_1413ACC80&&)*p; }
    MoveIterator_1413ACC80& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1413ACC80& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1413ACC80& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1413ACC80 tBegin, MoveIterator_1413ACC80 tEnd, Element_1413ACC80* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1413ACC80(*tBegin);
}

inline void Assign(Array_1413ACC80* pThis, MoveIterator_1413ACC80 tBegin, MoveIterator_1413ACC80 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_1413ACC80*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(Element_1413ACC80), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001413ACC80
void sub_00000001413ACC80(Array_1413ACC80* pThis, Array_1413ACC80* pOther)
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
    Assign(pThis, MoveIterator_1413ACC80(pOther->pData), MoveIterator_1413ACC80(pOther->pData + pOther->nSize));
}
