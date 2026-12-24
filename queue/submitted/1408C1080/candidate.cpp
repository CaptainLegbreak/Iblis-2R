// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
inline void* Allocate_1408C1080(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    IAllocator_415AEB00* pAllocator = (IAllocator_415AEB00*)&g_0000000141D0CEA0;
    return pAllocator->Alloc(nSize, 4);
}

struct Element_1408C1080 { int nValue; };
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1408C1080
{
    Element_1408C1080* pData;           // 0x00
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
    char aInline[300 * sizeof(Element_1408C1080)];   // 0x18

    Array_1408C1080(Array_1408C1080&& tOther);
};

struct MoveIterator_1408C1080
{
    Element_1408C1080* p;
    MoveIterator_1408C1080(Element_1408C1080* pItem) : p(pItem) {}
    Element_1408C1080&& operator*() const { return (Element_1408C1080&&)*p; }
    MoveIterator_1408C1080& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1408C1080& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1408C1080& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1408C1080 tBegin, MoveIterator_1408C1080 tEnd, Element_1408C1080* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1408C1080(*tBegin);
}

inline void Assign(Array_1408C1080* pThis, MoveIterator_1408C1080 tBegin, MoveIterator_1408C1080 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_1408C1080*)Allocate_1408C1080(nCount * sizeof(Element_1408C1080));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001408C1080
Array_1408C1080::Array_1408C1080(Array_1408C1080&& tOther)
{
    nSize = 0;
    pData = (Element_1408C1080*)aInline;
    nTagged = 300ull | 1ull << 63;
    Element_1408C1080* pItemsLocal = tOther.pData;
    Element_1408C1080*& pItems = pItemsLocal;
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
        Assign(this, MoveIterator_1408C1080(pItems), MoveIterator_1408C1080(pItems + tOther.nSize));
}
