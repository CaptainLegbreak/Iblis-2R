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

struct String_1401B0520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x30];                     // 0x18

    String_1401B0520(String_1401B0520&& other);   // 0x00000001401B0520
};

struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct OwnedPtr_1405A32A0
{
    void* p;

    OwnedPtr_1405A32A0(OwnedPtr_1405A32A0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
};

struct Element_1405A32A0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_1402A5050 tName;                 // 0x10
    String_1401B0520 tText;                 // 0xC8
    OwnedPtr_1405A32A0 tOwned;              // 0x110
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1405A32A0
{
    Element_1405A32A0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1405A32A0
{
    Element_1405A32A0* p;
    MoveIterator_1405A32A0(Element_1405A32A0* pItem) : p(pItem) {}
    Element_1405A32A0&& operator*() const { return (Element_1405A32A0&&)*p; }
    MoveIterator_1405A32A0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1405A32A0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1405A32A0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1405A32A0 tBegin, MoveIterator_1405A32A0 tEnd, Element_1405A32A0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1405A32A0(*tBegin);
}

inline void Assign(Array_1405A32A0* pThis, MoveIterator_1405A32A0 tBegin, MoveIterator_1405A32A0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1405A32A0*)pfnAlloc(pAllocator, nCount * sizeof(Element_1405A32A0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001405A32A0
void sub_00000001405A32A0(Array_1405A32A0* pThis, Array_1405A32A0* pOther)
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
    Assign(pThis, MoveIterator_1405A32A0(pOther->pData), MoveIterator_1405A32A0(pOther->pData + pOther->nSize));
}
