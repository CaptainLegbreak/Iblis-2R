// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
inline void* Allocate_1408A7960(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    IAllocator_415AEB00* pAllocator = (IAllocator_415AEB00*)&g_0000000141C1DCD0;
    return pAllocator->Alloc(nSize, 4);
}

struct Element_1408A7960 { int nKey; int nValue; };
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1408A7960
{
    Element_1408A7960* pData;           // 0x00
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
    char aInline[4 * sizeof(Element_1408A7960)];   // 0x18

    Array_1408A7960(Array_1408A7960&& tOther);
};

struct MoveIterator_1408A7960
{
    Element_1408A7960* p;
    MoveIterator_1408A7960(Element_1408A7960* pItem) : p(pItem) {}
    Element_1408A7960&& operator*() const { return (Element_1408A7960&&)*p; }
    MoveIterator_1408A7960& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1408A7960& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1408A7960& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1408A7960 tBegin, MoveIterator_1408A7960 tEnd, Element_1408A7960* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1408A7960(*tBegin);
}

inline void Assign(Array_1408A7960* pThis, MoveIterator_1408A7960 tBegin, MoveIterator_1408A7960 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_1408A7960*)Allocate_1408A7960(nCount * sizeof(Element_1408A7960));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001408A7960
Array_1408A7960::Array_1408A7960(Array_1408A7960&& tOther)
{
    nSize = 0;
    pData = (Element_1408A7960*)aInline;
    nTagged = 4 | 1ull << 63;
    Element_1408A7960* pItemsLocal = tOther.pData;
    Element_1408A7960*& pItems = pItemsLocal;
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
        Assign(this, MoveIterator_1408A7960(pItems), MoveIterator_1408A7960(pItems + tOther.nSize));
}
