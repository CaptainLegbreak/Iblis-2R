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

struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                     // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Values_1406F6070 { int a[5]; };

struct Element_1406F6070
{
    String_1402A5050 tName;                 // 0x00
    int nB8;                                // 0xB8
    Values_1406F6070 tValues;               // 0xBC
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1406F6070
{
    Element_1406F6070* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1406F6070
{
    Element_1406F6070* p;
    MoveIterator_1406F6070(Element_1406F6070* pItem) : p(pItem) {}
    Element_1406F6070&& operator*() const { return (Element_1406F6070&&)*p; }
    MoveIterator_1406F6070& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1406F6070& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1406F6070& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1406F6070 tBegin, MoveIterator_1406F6070 tEnd, Element_1406F6070* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1406F6070(*tBegin);
}

inline void Assign(Array_1406F6070* pThis, MoveIterator_1406F6070 tBegin, MoveIterator_1406F6070 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1406F6070*)pfnAlloc(pAllocator, nCount * sizeof(Element_1406F6070), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
struct Element_1406F5AA0;

// 0x00000001406F6070
void sub_00000001406F6070(Element_1406F5AA0* pArg1, const Element_1406F5AA0* pArg2)
{
    Array_1406F6070* pThis = (Array_1406F6070*)pArg1;
    Array_1406F6070* pOther = (Array_1406F6070*)pArg2;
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
    Assign(pThis, MoveIterator_1406F6070(pOther->pData), MoveIterator_1406F6070(pOther->pData + pOther->nSize));
}
