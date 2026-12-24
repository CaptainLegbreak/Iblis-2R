// iblis: std:c++17
// adds an element built from another at the end and gives it back
#include <new>
struct IMemory_1408E3170
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408E3170
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408E3170* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408E3170* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct List_1408E3170
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_1408E3170* pOther);   // 0x0000000140208280
    __forceinline List_1408E3170() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_1408E3170(List_1408E3170&& t) : List_1408E3170() { Assign(&t); }
    __forceinline ~List_1408E3170()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
};
struct Item_1408E3170
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    bool b20;                               // 0x20
    List_1408E3170 tList;                           // 0x28
    bool b40;                               // 0x40
};
void sub_000000014084E460(Item_1408E3170* pFirst, Item_1408E3170* pLast);   // 0x000000014084E460
// iblis: differs the same function, seen through the types this unit names
Item_1408E3170* sub_00000001408E3320(Item_1408E3170* pTo, Item_1408E3170* pFrom);   // 0x00000001408E3320
// iblis: differs the same function, seen through the types this unit names

struct Vector_1408E3170
{
    Item_1408E3170* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1408E3170* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1408E3170*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408E3170**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408E3170* p, Item_1408E3170* pEnd, Item_1408E3170* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408E3170(static_cast<Item_1408E3170&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408E3170* const pNew = static_cast<Item_1408E3170*>(Allocate(nNew * sizeof(Item_1408E3170), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_000000014084E460(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1408E3170* Add(Item_1408E3170* pFrom);
};

// 0x00000001408E3170
Item_1408E3170* Vector_1408E3170::Add(Item_1408E3170* pFrom)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408E3170* const pTo = pData + nSize;
    sub_00000001408E3320(pTo, pFrom);
    ++nSize;
    return pTo;
}
