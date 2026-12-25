// iblis: std:c++17
#include <iso646.h>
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

struct Array_140084210
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140084210() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    Array_140084210(Array_140084210&& tOther) : Array_140084210() { Assign(&tOther); }
    void Assign(Array_140084210* pOther);   // 0x0000000140085440
};
struct String_140084210
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140084210(String_140084210&& tOther);   // 0x000000014005D040
};
// A filter: its entries and its name.
struct Entry_140084210
{
    Array_140084210 tEntries;               // 0x00
    String_140084210 tName;                 // 0x18

    Entry_140084210(Entry_140084210&& o) : tEntries(static_cast<Array_140084210&&>(o.tEntries)), tName(static_cast<String_140084210&&>(o.tName)) {}
};
struct MoveIterator_1400843D0
{
    Entry_140084210* p;
    MoveIterator_1400843D0(Entry_140084210* pItem) : p(pItem) {}
    Entry_140084210&& operator*() const { return (Entry_140084210&&)*p; }
    MoveIterator_1400843D0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1400843D0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1400843D0& t) const { return p - t.p; }
};
inline void CopyRange(MoveIterator_1400843D0 tBegin, MoveIterator_1400843D0 tEnd, Entry_140084210* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Entry_140084210(*tBegin);
}
// A growable array of filters; the top bit of the capacity word marks storage it does not own.
struct Vector_1400843D0
{
    Entry_140084210* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_1400843D0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Vector_1400843D0(Vector_1400843D0&& tOther);
    inline void Assign(MoveIterator_1400843D0 tBegin, MoveIterator_1400843D0 tEnd)
    {
        const unsigned long long nCount = tEnd - tBegin;
        if (nCount > nCapacity  or  !bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            pData = (Entry_140084210*)pfnAlloc(pAllocator, nCount * sizeof(Entry_140084210), 16);
            bNotOwned = 0;
            nCapacity = nCount;
        }
        CopyRange(tBegin, tEnd, pData);
        nSize = nCount;
    }
};

// Takes the other array's storage when that array owns it, or moves its filters over one by one.
// 0x00000001400843D0
Vector_1400843D0::Vector_1400843D0(Vector_1400843D0&& tOther) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    MoveIterator_1400843D0 tFirst(tOther.pData);
    if (!tOther.bNotOwned)
    {
        pData = tFirst.p;
        bNotOwned = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
        return;
    }
    Assign(tFirst, MoveIterator_1400843D0(tOther.pData + tOther.nSize));
}

