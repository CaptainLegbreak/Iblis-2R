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

struct String_1404D4C60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

struct Element_1404DF9F0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1404D4C60 tName;                 // 0x08
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned long long n70;                 // 0x70
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1404DF9F0
{
    Element_1404DF9F0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1404DF9F0
{
    Element_1404DF9F0* p;
    MoveIterator_1404DF9F0(Element_1404DF9F0* pItem) : p(pItem) {}
    Element_1404DF9F0&& operator*() const { return (Element_1404DF9F0&&)*p; }
    MoveIterator_1404DF9F0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1404DF9F0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1404DF9F0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1404DF9F0 tBegin, MoveIterator_1404DF9F0 tEnd, Element_1404DF9F0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1404DF9F0(*tBegin);
}

inline void Assign(Array_1404DF9F0* pThis, MoveIterator_1404DF9F0 tBegin, MoveIterator_1404DF9F0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1404DF9F0*)pfnAlloc(pAllocator, nCount * sizeof(Element_1404DF9F0), 8);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001404DF9F0
void sub_00000001404DF9F0(Array_1404DF9F0* pThis, Array_1404DF9F0* pOther)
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
    Assign(pThis, MoveIterator_1404DF9F0(pOther->pData), MoveIterator_1404DF9F0(pOther->pData + pOther->nSize));
}
