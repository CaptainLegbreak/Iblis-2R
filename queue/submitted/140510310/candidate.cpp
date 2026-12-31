#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl { void* pfSlot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A reference with its counts, which a move leaves empty.
struct Ref_140510310
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
    Ref_140510310(Ref_140510310&& other) : pObject(other.pObject), pCounts(other.pCounts)
    {
        other.pObject = nullptr;
        other.pCounts = nullptr;
    }
};
// One reference.
struct Element_140510310
{
    Ref_140510310 tRef;                     // 0x00
    Element_140510310(Element_140510310&& other) : tRef((Ref_140510310&&)other.tRef) {}
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140510310
{
    Element_140510310* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140510310
{
    Element_140510310* p;
    MoveIterator_140510310(Element_140510310* pItem) : p(pItem) {}
    Element_140510310&& operator*() const { return (Element_140510310&&)*p; }
    MoveIterator_140510310& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140510310& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140510310& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140510310 tBegin, MoveIterator_140510310 tEnd, Element_140510310* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140510310(*tBegin);
}

inline void Assign(Array_140510310* pThis, MoveIterator_140510310 tBegin, MoveIterator_140510310 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140510310*)pfnAlloc(pAllocator, nCount * sizeof(Element_140510310), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140510310
void sub_0000000140510310(Array_140510310* pThis, Array_140510310* pOther)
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
    Assign(pThis, MoveIterator_140510310(pOther->pData), MoveIterator_140510310(pOther->pData + pOther->nSize));
}
