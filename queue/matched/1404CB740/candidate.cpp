#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl { void* pfSlot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A reference with its counts, which a move leaves empty.
struct Ref_1404CB740
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
    Ref_1404CB740(Ref_1404CB740&& other) : pObject(other.pObject), pCounts(other.pCounts)
    {
        other.pObject = nullptr;
        other.pCounts = nullptr;
    }
};
// The reference and two plain values.
struct Element_1404CB740
{
    Ref_1404CB740 tRef;                     // 0x00
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    Element_1404CB740(Element_1404CB740&& other) : tRef((Ref_1404CB740&&)other.tRef), n10(other.n10), n18(other.n18) {}
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1404CB740
{
    Element_1404CB740* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1404CB740
{
    Element_1404CB740* p;
    MoveIterator_1404CB740(Element_1404CB740* pItem) : p(pItem) {}
    Element_1404CB740&& operator*() const { return (Element_1404CB740&&)*p; }
    MoveIterator_1404CB740& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1404CB740& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1404CB740& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1404CB740 tBegin, MoveIterator_1404CB740 tEnd, Element_1404CB740* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1404CB740(*tBegin);
}

inline void Assign(Array_1404CB740* pThis, MoveIterator_1404CB740 tBegin, MoveIterator_1404CB740 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1404CB740*)pfnAlloc(pAllocator, nCount * sizeof(Element_1404CB740), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001404CB740
void sub_00000001404CB740(Array_1404CB740* pThis, Array_1404CB740* pOther)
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
    Assign(pThis, MoveIterator_1404CB740(pOther->pData), MoveIterator_1404CB740(pOther->pData + pOther->nSize));
}
