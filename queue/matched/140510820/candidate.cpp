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

struct OwnedPtr_140548870
{
    void* p;

    OwnedPtr_140548870(OwnedPtr_140548870&& tOther) : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct Pair_140548870
{
    float x;
    float y;
};

struct Part_140548870
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    Pair_140548870 t10;                 // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    void* p40;                          // 0x40
    OwnedPtr_140548870 tOwned;          // 0x48
};

struct Block_140548870
{
    float a[4];
};

struct Object_140548870
{
    int n00;                            // 0x00
    Part_140548870 tFirst;              // 0x08
    Part_140548870 tSecond;             // 0x58
    Block_140548870 tBlock;             // 0xA8
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC

    Object_140548870(Object_140548870&& tOther) = default;
};

// non-original: the move constructor, written as a function in this unit so that the caller knows which registers it leaves alone (LTCG did).
// 0x0000000140548870
static __declspec(noinline) Object_140548870* sub_0000000140548870(Object_140548870* pTo, Object_140548870* pFrom)
{
    return new (pTo) Object_140548870((Object_140548870&&)*pFrom);
}

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140510820
{
    Object_140548870* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140510820
{
    Object_140548870* p;
    MoveIterator_140510820(Object_140548870* pItem) : p(pItem) {}
    MoveIterator_140510820& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140510820& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140510820& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140510820 tBegin, MoveIterator_140510820 tEnd, Object_140548870* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        sub_0000000140548870(pDest, tBegin.p);
}

inline void Assign(Array_140510820* pThis, MoveIterator_140510820 tBegin, MoveIterator_140510820 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Object_140548870*)pfnAlloc(pAllocator, nCount * sizeof(Object_140548870), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140510820
void sub_0000000140510820(Array_140510820* pThis, Array_140510820* pOther)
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
    Assign(pThis, MoveIterator_140510820(pOther->pData), MoveIterator_140510820(pOther->pData + pOther->nSize));
}
