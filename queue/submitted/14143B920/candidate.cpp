#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

unsigned long long* Info_14143AE60(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x0000000141439980

// A 0xC8-byte element; 0x141439980 moves it over.
struct Element_14143B920
{
    unsigned long long aData[0xC8 / 8];

    Element_14143B920(Element_14143B920&& tOther) { Info_14143AE60(aData, tOther.aData); }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14143B920
{
    Element_14143B920* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14143B920(Array_14143B920&& tOther);
};

struct MoveIterator_14143B920
{
    Element_14143B920* p;
    MoveIterator_14143B920(Element_14143B920* pItem) : p(pItem) {}
    Element_14143B920&& operator*() const { return (Element_14143B920&&)*p; }
    MoveIterator_14143B920& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14143B920& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14143B920& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14143B920 tBegin, MoveIterator_14143B920 tEnd, Element_14143B920* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14143B920(*tBegin);
}

inline void Assign(Array_14143B920* pThis, MoveIterator_14143B920 tBegin, MoveIterator_14143B920 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pThis->pData = (Element_14143B920*)pAllocator->Alloc(nCount * sizeof(Element_14143B920), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014143B920
Array_14143B920::Array_14143B920(Array_14143B920&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    if (!tOther.bNotOwned)
    {
        pData = tOther.pData;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
        Assign(this, MoveIterator_14143B920(tOther.pData), MoveIterator_14143B920(tOther.pData + tOther.nSize));
}
