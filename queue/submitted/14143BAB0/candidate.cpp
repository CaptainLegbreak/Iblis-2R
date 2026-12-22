#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An owning pointer: moving it leaves the source empty.
struct Element_14143BAB0
{
    void* p;

    Element_14143BAB0(Element_14143BAB0&& other) : p(other.p) { other.p = nullptr; }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14143BAB0
{
    Element_14143BAB0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14143BAB0
{
    Element_14143BAB0* p;
    MoveIterator_14143BAB0(Element_14143BAB0* pItem) : p(pItem) {}
    Element_14143BAB0&& operator*() const { return (Element_14143BAB0&&)*p; }
    MoveIterator_14143BAB0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14143BAB0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14143BAB0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14143BAB0 tBegin, MoveIterator_14143BAB0 tEnd, Element_14143BAB0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14143BAB0(*tBegin);
}

inline void Assign(Array_14143BAB0* pThis, MoveIterator_14143BAB0 tBegin, MoveIterator_14143BAB0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_14143BAB0*)sub_0000000140BB4BD0()->Alloc(nCount * sizeof(Element_14143BAB0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014143BAB0
void sub_000000014143BAB0(Array_14143BAB0* pThis, Array_14143BAB0* pOther)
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
    Assign(pThis, MoveIterator_14143BAB0(pOther->pData), MoveIterator_14143BAB0(pOther->pData + pOther->nSize));
}
