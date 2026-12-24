#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_14027DE10;
struct AllocatorVtbl_14027DE10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14027DE10* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14027DE10
{
    AllocatorVtbl_14027DE10* pVtbl;
};
struct Element_14027DE10
{
    unsigned long long aWords[8];
};
struct Array_14027DE10
{
    Element_14027DE10* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
};
void sub_000000014027DE10(Array_14027DE10* pThis, Array_14027DE10* pOther);   // 0x000000014027DE10

// An array with room for 15 elements inside it; starts on the inline buffer.
struct SmallArray_14027F8C0 : Array_14027DE10
{
    Element_14027DE10 aInline[15];          // 0x18

    SmallArray_14027F8C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacityWord = 0x800000000000000Full;
    }
};

struct Entry_14027F8C0
{
    int nId;                                // 0x00
    SmallArray_14027F8C0 tItems;            // 0x08

    Entry_14027F8C0(Entry_14027F8C0&& tOther) : nId(tOther.nId)
    {
        sub_000000014027DE10(&tItems, &tOther.tItems);
    }
};

struct Array_14027F8C0
{
    Entry_14027F8C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        long long nCapacityWord;
    };

    Array_14027F8C0(Array_14027F8C0&& tOther);
};

// Move constructor: takes the other array's storage when it owns it, else moves its entries into new storage.
// 0x000000014027F8C0
Array_14027F8C0::Array_14027F8C0(Array_14027F8C0&& tOther)
{
    pData = nullptr;
    nSize = 0;
    nCapacityWord = 0;
    Entry_14027F8C0* pFirst = tOther.pData;
    if (tOther.nCapacityWord >= 0)
    {
        pData = pFirst;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        return;
    }
    Entry_14027F8C0* pLast = pFirst + tOther.nSize;
    unsigned long long nCount = pLast - pFirst;
    Allocator_14027DE10* pAllocator = (Allocator_14027DE10*)sub_0000000140B3AC60();
    Entry_14027F8C0* pDest = (Entry_14027F8C0*)pAllocator->pVtbl->pfnAllocate(pAllocator, nCount * sizeof(Entry_14027F8C0), 0x10);
    pData = pDest;
    nCapacity = nCount;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_14027F8C0(static_cast<Entry_14027F8C0&&>(*pFirst));
    nSize = nCount;
}
