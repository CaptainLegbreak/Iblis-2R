#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_1402C71E0;
struct AllocatorVtbl_1402C71E0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1402C71E0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1402C71E0
{
    AllocatorVtbl_1402C71E0* pVtbl;
};
struct Element_1402C71E0
{
    unsigned long long aWords[8];
};
struct Array_1402C71E0
{
    Element_1402C71E0* pData;                 // 0x00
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
void sub_00000001402C71E0(Array_1402C71E0* pThis, Array_1402C71E0* pOther);   // 0x00000001402C71E0

// An array with room for 15 elements inside it; starts on the inline buffer.
struct SmallArray_1402C8DA0 : Array_1402C71E0
{
    Element_1402C71E0 aInline[15];          // 0x18

    SmallArray_1402C8DA0()
    {
        nSize = 0;
        pData = aInline;
        nCapacityWord = 0x800000000000000Full;
    }
};

struct Entry_1402C8DA0
{
    int nId;                                // 0x00
    SmallArray_1402C8DA0 tItems;            // 0x08

    Entry_1402C8DA0(Entry_1402C8DA0&& tOther) : nId(tOther.nId)
    {
        sub_00000001402C71E0(&tItems, &tOther.tItems);
    }
};

struct Array_1402C8DA0
{
    Entry_1402C8DA0* pData;                 // 0x00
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

    Array_1402C8DA0(Array_1402C8DA0&& tOther);
};

// Move constructor: takes the other array's storage when it owns it, else moves its entries into new storage.
// 0x00000001402C8DA0
Array_1402C8DA0::Array_1402C8DA0(Array_1402C8DA0&& tOther)
{
    pData = nullptr;
    nSize = 0;
    nCapacityWord = 0;
    Entry_1402C8DA0* pFirst = tOther.pData;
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
    Entry_1402C8DA0* pLast = pFirst + tOther.nSize;
    unsigned long long nCount = pLast - pFirst;
    Allocator_1402C71E0* pAllocator = (Allocator_1402C71E0*)sub_0000000140BB4BD0();
    Entry_1402C8DA0* pDest = (Entry_1402C8DA0*)pAllocator->pVtbl->pfnAllocate(pAllocator, nCount * sizeof(Entry_1402C8DA0), 0x10);
    pData = pDest;
    nCapacity = nCount;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_1402C8DA0(static_cast<Entry_1402C8DA0&&>(*pFirst));
    nSize = nCount;
}
