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

struct OwnedPtr_1405B7340
{
    void* p;

    OwnedPtr_1405B7340(OwnedPtr_1405B7340&& tOther) : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct Pair_1405B7340
{
    float x;
    float y;
};

struct Part_1405B7340
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    Pair_1405B7340 t10;                 // 0x10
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
    OwnedPtr_1405B7340 tOwned;          // 0x48
};

struct Block_1405B7340
{
    float a[4];
};

struct Object_1405B7340
{
    int n00;                            // 0x00
    Part_1405B7340 tFirst;              // 0x08
    Part_1405B7340 tSecond;             // 0x58
    Block_1405B7340 tBlock;             // 0xA8
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC

    Object_1405B7340(Object_1405B7340&& tOther) = default;
};

// non-original: the move constructor, written as a function in this unit so that the caller knows which registers it leaves alone (LTCG did).
// 0x00000001405B7340
static __declspec(noinline) Object_1405B7340* sub_00000001405B7340(Object_1405B7340* pTo, Object_1405B7340* pFrom)
{
    return new (pTo) Object_1405B7340((Object_1405B7340&&)*pFrom);
}

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14057F230
{
    Object_1405B7340* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_14057F230
{
    Object_1405B7340* p;
    MoveIterator_14057F230(Object_1405B7340* pItem) : p(pItem) {}
    MoveIterator_14057F230& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14057F230& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14057F230& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14057F230 tBegin, MoveIterator_14057F230 tEnd, Object_1405B7340* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        sub_00000001405B7340(pDest, tBegin.p);
}

inline void Assign(Array_14057F230* pThis, MoveIterator_14057F230 tBegin, MoveIterator_14057F230 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Object_1405B7340*)pfnAlloc(pAllocator, nCount * sizeof(Object_1405B7340), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x000000014057F230
void sub_000000014057F230(Array_14057F230* pThis, Array_14057F230* pOther)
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
    Assign(pThis, MoveIterator_14057F230(pOther->pData), MoveIterator_14057F230(pOther->pData + pOther->nSize));
}
