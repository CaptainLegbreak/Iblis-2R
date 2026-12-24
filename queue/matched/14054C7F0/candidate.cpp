// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A reference and its counts; moving it leaves the source empty.
struct Element_14054C7F0
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
    Element_14054C7F0(Element_14054C7F0&& other) : pObject(other.pObject), pCounts(other.pCounts)
    {
        other.pObject = nullptr;
        other.pCounts = nullptr;
    }
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14054C7F0
{
    Element_14054C7F0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        unsigned long long nTagged;         // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };
    char aInline[10 * sizeof(Element_14054C7F0)];   // 0x18

    Array_14054C7F0(Array_14054C7F0&& tOther);
};

struct MoveIterator_14054C7F0
{
    Element_14054C7F0* p;
    MoveIterator_14054C7F0(Element_14054C7F0* pItem) : p(pItem) {}
    Element_14054C7F0&& operator*() const { return (Element_14054C7F0&&)*p; }
    MoveIterator_14054C7F0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14054C7F0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14054C7F0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14054C7F0 tBegin, MoveIterator_14054C7F0 tEnd, Element_14054C7F0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14054C7F0(*tBegin);
}

inline void Assign(Array_14054C7F0* pThis, MoveIterator_14054C7F0 tBegin, MoveIterator_14054C7F0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_14054C7F0*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(Element_14054C7F0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014054C7F0
Array_14054C7F0::Array_14054C7F0(Array_14054C7F0&& tOther)
    : pData((Element_14054C7F0*)aInline), nSize(0), nTagged(10ull | 1ull << 63)
{
    Element_14054C7F0* pItemsLocal = tOther.pData;
    Element_14054C7F0*& pItems = pItemsLocal;
    if (!tOther.bNotOwned)
    {
        bNotOwned = 0;
        pData = pItems;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
        Assign(this, MoveIterator_14054C7F0(pItems), MoveIterator_14054C7F0(pItemsLocal + tOther.nSize));
}
