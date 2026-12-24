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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_00000001404CA9E0;
void sub_00000001404CB740(Array_00000001404CA9E0* pDest, const Array_00000001404CA9E0* pSrc);   // 0x00000001404CB740

// An entry: a word and an array of its own, which is moved.
struct Inner_1404CB870
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Inner_1404CB870(Inner_1404CB870&& other) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        sub_00000001404CB740(reinterpret_cast<Array_00000001404CA9E0*>(this), reinterpret_cast<const Array_00000001404CA9E0*>(&other));
    }
};

struct Key_1404CB870
{
    unsigned long long nValue;
};

struct Element_1404CB870
{
    Key_1404CB870 a;                        // 0x00
    Inner_1404CB870 b;                      // 0x08

    __forceinline Element_1404CB870(Element_1404CB870&& o) : a(o.a), b(static_cast<Inner_1404CB870&&>(o.b)) {}
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1404CB870
{
    Element_1404CB870* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1404CB870(Array_1404CB870&& tOther);
};

struct MoveIterator_1404CB870
{
    Element_1404CB870* p;
    MoveIterator_1404CB870(Element_1404CB870* pItem) : p(pItem) {}
    Element_1404CB870&& operator*() const { return (Element_1404CB870&&)*p; }
    MoveIterator_1404CB870& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1404CB870& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1404CB870& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1404CB870 tBegin, MoveIterator_1404CB870 tEnd, Element_1404CB870* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1404CB870(*tBegin);
}

inline void Assign(Array_1404CB870* pThis, MoveIterator_1404CB870 tBegin, MoveIterator_1404CB870 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_1404CB870*)pfnAlloc(pAllocator, nCount * sizeof(Element_1404CB870), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Takes the other array's storage when it owns it, or moves the elements over into storage of its own.
// 0x00000001404CB870
Array_1404CB870::Array_1404CB870(Array_1404CB870&& tOther)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{ { void* q_; if (tOther.pData) q_ = 0; else q_ = (void*)(tOther.pData); if (q_) { _ReadWriteBarrier(); } }
    Element_1404CB870* pItems = tOther.pData;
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
        Assign(this, MoveIterator_1404CB870(pItems), MoveIterator_1404CB870(pItems + tOther.nSize));
}
