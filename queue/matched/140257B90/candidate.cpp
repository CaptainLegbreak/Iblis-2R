// iblis: std:c++17
// Move-assigns a record that holds one array of 8-byte entries among plain fields: the array's storage is taken
// over when the source owns it and its entries are moved into new storage when it does not; every other field is copied.
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* pSlot10;
    void* pSlot18;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long Element_140257B90;

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140257B90
{
    Element_140257B90* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_140257B90& operator=(Array_140257B90&& tOther);
};

struct MoveIterator_140257B90
{
    Element_140257B90* p;
    MoveIterator_140257B90(Element_140257B90* pItem) : p(pItem) {}
    Element_140257B90&& operator*() const { return (Element_140257B90&&)*p; }
    MoveIterator_140257B90& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140257B90& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140257B90& t) const { return p - t.p; }
};

__forceinline void CopyRange(MoveIterator_140257B90 tBegin, MoveIterator_140257B90 tEnd, Element_140257B90* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140257B90(*tBegin);
}

__forceinline void Assign(Array_140257B90* pThis, MoveIterator_140257B90 tBegin, MoveIterator_140257B90 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        pThis->pData = (Element_140257B90*)pfnAlloc(pAllocator, nCount * sizeof(Element_140257B90), 16);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

__forceinline Array_140257B90& Array_140257B90::operator=(Array_140257B90&& tOther)
{
    if (this != &tOther)
    {
        if (!bNotOwned)
        {
            Element_140257B90* pOld = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pOld);
            pData = nullptr;
        }
        if (!tOther.bNotOwned)
        {
            pData = tOther.pData;
            bNotOwned = 0;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            tOther.nCapacity = 0;
        }
        else
        {
            nSize = 0;
            Assign(this, MoveIterator_140257B90(tOther.pData), MoveIterator_140257B90(tOther.pData + tOther.nSize));
        }
    }
    return *this;
}

struct Block16_140257B90
{
    int aValues[4];
};
struct Block256_140257B90
{
    unsigned char aData[0x100];
};

struct Record_140257B90
{
    unsigned long long nUnk00;              // 0x00
    int nUnk08;                             // 0x08
    Array_140257B90 tEntries;               // 0x10
    unsigned short aUnk28[4];               // 0x28  an array: its copy loop leaves the original's aligned label
    unsigned long long nUnk30;              // 0x30
    unsigned long long nUnk38;              // 0x38
    unsigned long long nUnk40;              // 0x40
    unsigned long long nUnk48;              // 0x48
    int nUnk50;                             // 0x50
    unsigned long long nUnk58;              // 0x58
    Block16_140257B90 tUnk60;               // 0x60
    unsigned char nUnk70;                   // 0x70
    int nUnk74;                             // 0x74
    unsigned long long nUnk78;              // 0x78
    int nUnk80;                             // 0x80
    unsigned long long nUnk88;              // 0x88
    unsigned long long nUnk90;              // 0x90
    unsigned long long nUnk98;              // 0x98
    int nUnkA0;                             // 0xA0
    unsigned long long nUnkA8;              // 0xA8
    Block256_140257B90 tUnkB0;              // 0xB0
    unsigned long long nUnk1B0;             // 0x1B0
    unsigned long long nUnk1B8;             // 0x1B8

    __forceinline Record_140257B90& operator=(Record_140257B90&&) = default;
};

// 0x0000000140257B90
Record_140257B90* sub_0000000140257B90(Record_140257B90* pThis, Record_140257B90* pOther)
{
    *pThis = static_cast<Record_140257B90&&>(*pOther);
    return pThis;
}
