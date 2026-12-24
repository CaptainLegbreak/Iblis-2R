#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl { void* pfSlot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A reference with its counts, which a move leaves empty.
struct Ref_140539FE0
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08
    Ref_140539FE0(Ref_140539FE0&& other) : pObject(other.pObject), pCounts(other.pCounts)
    {
        other.pObject = nullptr;
        other.pCounts = nullptr;
    }
};
// The reference and two plain values.
struct Element_140539FE0
{
    Ref_140539FE0 tRef;                     // 0x00
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    Element_140539FE0(Element_140539FE0&& other) : tRef((Ref_140539FE0&&)other.tRef), n10(other.n10), n18(other.n18) {}
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140539FE0
{
    Element_140539FE0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140539FE0
{
    Element_140539FE0* p;
    MoveIterator_140539FE0(Element_140539FE0* pItem) : p(pItem) {}
    Element_140539FE0&& operator*() const { return (Element_140539FE0&&)*p; }
    MoveIterator_140539FE0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140539FE0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140539FE0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140539FE0 tBegin, MoveIterator_140539FE0 tEnd, Element_140539FE0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140539FE0(*tBegin);
}

inline void Assign(Array_140539FE0* pThis, MoveIterator_140539FE0 tBegin, MoveIterator_140539FE0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140539FE0*)pfnAlloc(pAllocator, nCount * sizeof(Element_140539FE0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140539FE0
void sub_0000000140539FE0(Array_140539FE0* pThis, Array_140539FE0* pOther)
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
    Assign(pThis, MoveIterator_140539FE0(pOther->pData), MoveIterator_140539FE0(pOther->pData + pOther->nSize));
}
