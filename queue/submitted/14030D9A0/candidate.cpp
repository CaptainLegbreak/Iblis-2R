// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Copies a variant's value for one alternative: 8 or 16 bytes.
struct Visitor_1402DF4D0
{
};
void sub_00000001402DFAF0(Visitor_1402DF4D0* pVisitor, void* pTo, const void* pFrom);   // 0x00000001402DFAF0
// iblis: differs the member function seen through the variant's jump table, as in 0x00000001402DF4D0
void sub_000000014030DF20(Visitor_1402DF4D0* pVisitor, void* pTo, const void* pFrom);   // 0x000000014030DF20
// iblis: differs the member function seen through the variant's jump table

// A variant of an 8-byte and a 16-byte alternative.
struct Variant_14030D9A0
{
    unsigned long long aValue[2];           // 0x00
    unsigned long long nIndex;              // 0x10

    Variant_14030D9A0(Variant_14030D9A0&& o) : nIndex(~0ull)
    {
        if (o.nIndex != ~0ull)
        {
            Visitor_1402DF4D0 tVisitor;
            void (*apfn[])(Visitor_1402DF4D0*, void*, const void*) = { sub_00000001402DFAF0, sub_000000014030DF20 };
            apfn[o.nIndex](&tVisitor, this, &o);
            nIndex = o.nIndex;
        }
    }
};

struct Element_14030D9A0
{
    Variant_14030D9A0 tValue;               // 0x00
    unsigned long long n18;                 // 0x18
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14030D9A0
{
    Element_14030D9A0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14030D9A0
{
    Element_14030D9A0* p;
    MoveIterator_14030D9A0(Element_14030D9A0* pItem) : p(pItem) {}
    Element_14030D9A0&& operator*() const { return (Element_14030D9A0&&)*p; }
    MoveIterator_14030D9A0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14030D9A0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14030D9A0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14030D9A0 tBegin, MoveIterator_14030D9A0 tEnd, Element_14030D9A0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14030D9A0(*tBegin);
}

inline void Assign(Array_14030D9A0* pThis, MoveIterator_14030D9A0 tBegin, MoveIterator_14030D9A0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14030D9A0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14030D9A0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014030D9A0
void sub_000000014030D9A0(Array_14030D9A0* pThis, Array_14030D9A0* pOther)
{ Array_14030D9A0*& l_pOther = pOther;
    if (!l_pOther->bNotOwned)
    {
        pThis->pData = l_pOther->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = l_pOther->nSize;
        pThis->nCapacity = l_pOther->nCapacity;
        l_pOther->pData = nullptr;
        l_pOther->nSize = 0;
        l_pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Assign(pThis, MoveIterator_14030D9A0(l_pOther->pData), MoveIterator_14030D9A0(l_pOther->pData + l_pOther->nSize));
}
