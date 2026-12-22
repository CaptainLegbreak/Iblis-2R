// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

struct Array_0000000140539280;
void sub_0000000140539FE0(Array_0000000140539280* pDest, const Array_0000000140539280* pSrc);   // 0x0000000140539FE0

// An entry: a word and an array of its own, which is moved.
struct Inner_14053A110
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Inner_14053A110(Inner_14053A110&& other) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        sub_0000000140539FE0(reinterpret_cast<Array_0000000140539280*>(this), reinterpret_cast<const Array_0000000140539280*>(&other));
    }
};

struct Key_14053A110
{
    unsigned long long nValue;
};

struct Element_14053A110
{
    Key_14053A110 a;                        // 0x00
    Inner_14053A110 b;                      // 0x08

    __forceinline Element_14053A110(Element_14053A110&& o) : a(o.a), b(static_cast<Inner_14053A110&&>(o.b)) {}
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_14053A110
{
    Element_14053A110* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14053A110(Array_14053A110&& tOther);
};

struct MoveIterator_14053A110
{
    Element_14053A110* p;
    MoveIterator_14053A110(Element_14053A110* pItem) : p(pItem) {}
    Element_14053A110&& operator*() const { return (Element_14053A110&&)*p; }
    MoveIterator_14053A110& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14053A110& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14053A110& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14053A110 tBegin, MoveIterator_14053A110 tEnd, Element_14053A110* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14053A110(*tBegin);
}

inline void Assign(Array_14053A110* pThis, MoveIterator_14053A110 tBegin, MoveIterator_14053A110 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_14053A110*)pfnAlloc(pAllocator, nCount * sizeof(Element_14053A110), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x000000014053A110
Array_14053A110::Array_14053A110(Array_14053A110&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{ { void* q_; if (tOther.pData) q_ = 0; else q_ = (void*)(tOther.pData); if (q_) { _ReadWriteBarrier(); } }
    Element_14053A110* pItems = tOther.pData;
    if (!tOther.bNotOwned)
    {
        pData = pItems;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
        Assign(this, MoveIterator_14053A110(pItems), MoveIterator_14053A110(pItems + tOther.nSize));
}
