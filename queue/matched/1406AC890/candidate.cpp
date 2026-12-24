#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl { void* pfSlot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An entry with something it owns: moving it leaves the source's pointer empty.
struct Owned_1406AC890
{
    void* p;
    Owned_1406AC890(Owned_1406AC890&& other) : p(other.Take()) {}
    void* Take() { void* pTaken = p; p = nullptr; return pTaken; }
};
struct Element_1406AC890
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Owned_1406AC890 tOwned;                 // 0x10
    bool b18;                               // 0x18
    Element_1406AC890(Element_1406AC890&& other) : p00(other.p00), p08(other.p08), tOwned((Owned_1406AC890&&)other.tOwned), b18(other.b18) {}
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1406AC890
{
    Element_1406AC890* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1406AC890
{
    Element_1406AC890* p;
    MoveIterator_1406AC890(Element_1406AC890* pItem) : p(pItem) {}
    Element_1406AC890&& operator*() const { return (Element_1406AC890&&)*p; }
    MoveIterator_1406AC890& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1406AC890& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1406AC890& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1406AC890 tBegin, MoveIterator_1406AC890 tEnd, Element_1406AC890* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1406AC890(*tBegin);
}

inline void Assign(Array_1406AC890* pThis, MoveIterator_1406AC890 tBegin, MoveIterator_1406AC890 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1406AC890*)pfnAlloc(pAllocator, nCount * sizeof(Element_1406AC890), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001406AC890
void sub_00000001406AC890(Array_1406AC890* pThis, Array_1406AC890* pOther)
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
    Assign(pThis, MoveIterator_1406AC890(pOther->pData), MoveIterator_1406AC890(pOther->pData + pOther->nSize));
}
