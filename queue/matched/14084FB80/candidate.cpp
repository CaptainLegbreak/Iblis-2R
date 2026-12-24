// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
inline void* Allocate_14084FB80(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    IAllocator_415AEB00* pAllocator = (IAllocator_415AEB00*)&g_0000000141C1DCD0;
    return pAllocator->Alloc(nSize, 4);
}

struct Element_14084FB80 { int nValue; };
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14084FB80
{
    Element_14084FB80* pData;           // 0x00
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
    char aInline[300 * sizeof(Element_14084FB80)];   // 0x18

    Array_14084FB80(Array_14084FB80&& tOther);
};

struct MoveIterator_14084FB80
{
    Element_14084FB80* p;
    MoveIterator_14084FB80(Element_14084FB80* pItem) : p(pItem) {}
    Element_14084FB80&& operator*() const { return (Element_14084FB80&&)*p; }
    MoveIterator_14084FB80& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14084FB80& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14084FB80& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14084FB80 tBegin, MoveIterator_14084FB80 tEnd, Element_14084FB80* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14084FB80(*tBegin);
}

inline void Assign(Array_14084FB80* pThis, MoveIterator_14084FB80 tBegin, MoveIterator_14084FB80 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_14084FB80*)Allocate_14084FB80(nCount * sizeof(Element_14084FB80));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014084FB80
Array_14084FB80::Array_14084FB80(Array_14084FB80&& tOther)
{
    nSize = 0;
    pData = (Element_14084FB80*)aInline;
    nTagged = 300ull | 1ull << 63;
    Element_14084FB80* pItemsLocal = tOther.pData;
    Element_14084FB80*& pItems = pItemsLocal;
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
        Assign(this, MoveIterator_14084FB80(pItems), MoveIterator_14084FB80(pItems + tOther.nSize));
}
