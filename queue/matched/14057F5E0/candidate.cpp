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

struct OwnedPtr_14057F5E0
{
    void* p;

    OwnedPtr_14057F5E0(OwnedPtr_14057F5E0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
};

struct Element_14057F5E0
{
    int n00;                                // 0x00
    bool b04;                               // 0x04
    int n08;                                // 0x08
    String_1402A5050 tName;                 // 0x10
    OwnedPtr_14057F5E0 tOwned;              // 0xC8
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14057F5E0
{
    Element_14057F5E0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14057F5E0
{
    Element_14057F5E0* p;
    MoveIterator_14057F5E0(Element_14057F5E0* pItem) : p(pItem) {}
    Element_14057F5E0&& operator*() const { return (Element_14057F5E0&&)*p; }
    MoveIterator_14057F5E0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14057F5E0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14057F5E0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14057F5E0 tBegin, MoveIterator_14057F5E0 tEnd, Element_14057F5E0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14057F5E0(*tBegin);
}

inline void Assign(Array_14057F5E0* pThis, MoveIterator_14057F5E0 tBegin, MoveIterator_14057F5E0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14057F5E0*)pfnAlloc(pAllocator, nCount * sizeof(Element_14057F5E0), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014057F5E0
void sub_000000014057F5E0(Array_14057F5E0* pThis, Array_14057F5E0* pOther)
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
    Assign(pThis, MoveIterator_14057F5E0(pOther->pData), MoveIterator_14057F5E0(pOther->pData + pOther->nSize));
}
