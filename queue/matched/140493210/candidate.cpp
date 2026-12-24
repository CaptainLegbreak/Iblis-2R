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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140488540
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_140488540(String_140488540&& other);   // 0x0000000140488540
};

struct Element_140493210
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_140488540 tName;                 // 0x08
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned long long n70;                 // 0x70
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140493210
{
    Element_140493210* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140493210
{
    Element_140493210* p;
    MoveIterator_140493210(Element_140493210* pItem) : p(pItem) {}
    Element_140493210&& operator*() const { return (Element_140493210&&)*p; }
    MoveIterator_140493210& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140493210& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140493210& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140493210 tBegin, MoveIterator_140493210 tEnd, Element_140493210* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140493210(*tBegin);
}

inline void Assign(Array_140493210* pThis, MoveIterator_140493210 tBegin, MoveIterator_140493210 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140493210*)pfnAlloc(pAllocator, nCount * sizeof(Element_140493210), 8);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140493210
void sub_0000000140493210(Array_140493210* pThis, Array_140493210* pOther)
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
    Assign(pThis, MoveIterator_140493210(pOther->pData), MoveIterator_140493210(pOther->pData + pOther->nSize));
}
