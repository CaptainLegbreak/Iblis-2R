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
    char aData[0xB8];

    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14070EED0
{
    String_1402A5050* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14070EED0
{
    String_1402A5050* p;
    MoveIterator_14070EED0(String_1402A5050* pItem) : p(pItem) {}
    String_1402A5050&& operator*() const { return (String_1402A5050&&)*p; }
    MoveIterator_14070EED0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14070EED0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14070EED0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14070EED0 tBegin, MoveIterator_14070EED0 tEnd, String_1402A5050* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) String_1402A5050(*tBegin);
}

inline void Assign(Array_14070EED0* pThis, MoveIterator_14070EED0 tBegin, MoveIterator_14070EED0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (String_1402A5050*)pfnAlloc(pAllocator, nCount * sizeof(String_1402A5050), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014070EED0
void sub_000000014070EED0(Array_14070EED0* pThis, Array_14070EED0* pOther)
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
    Assign(pThis, MoveIterator_14070EED0(pOther->pData), MoveIterator_14070EED0(pOther->pData + pOther->nSize));
}
