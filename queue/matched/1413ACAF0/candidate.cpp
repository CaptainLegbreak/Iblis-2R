#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

unsigned long long* Info_1413AC030(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001413AAB50

// A 0xC8-byte element; 0x1413AAB50 moves it over.
struct Element_1413ACAF0
{
    unsigned long long aData[0xC8 / 8];

    Element_1413ACAF0(Element_1413ACAF0&& tOther) { Info_1413AC030(aData, tOther.aData); }
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1413ACAF0
{
    Element_1413ACAF0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1413ACAF0(Array_1413ACAF0&& tOther);
};

struct MoveIterator_1413ACAF0
{
    Element_1413ACAF0* p;
    MoveIterator_1413ACAF0(Element_1413ACAF0* pItem) : p(pItem) {}
    Element_1413ACAF0&& operator*() const { return (Element_1413ACAF0&&)*p; }
    MoveIterator_1413ACAF0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1413ACAF0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1413ACAF0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1413ACAF0 tBegin, MoveIterator_1413ACAF0 tEnd, Element_1413ACAF0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1413ACAF0(*tBegin);
}

inline void Assign(Array_1413ACAF0* pThis, MoveIterator_1413ACAF0 tBegin, MoveIterator_1413ACAF0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        pThis->pData = (Element_1413ACAF0*)pAllocator->Alloc(nCount * sizeof(Element_1413ACAF0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001413ACAF0
Array_1413ACAF0::Array_1413ACAF0(Array_1413ACAF0&& tOther)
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
        Assign(this, MoveIterator_1413ACAF0(tOther.pData), MoveIterator_1413ACAF0(tOther.pData + tOther.nSize));
}
