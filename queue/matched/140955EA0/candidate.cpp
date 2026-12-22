// iblis: std:c++17
// adds an element built from another at the end and gives it back
#include <new>
struct IMemory_140955EA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140955EA0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140955EA0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140955EA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct List_140955EA0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_140955EA0* pOther);   // 0x000000014024D5D0
    __forceinline List_140955EA0() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_140955EA0(List_140955EA0&& t) : List_140955EA0() { Assign(&t); }
    __forceinline ~List_140955EA0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
};
struct Item_140955EA0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    bool b20;                               // 0x20
    List_140955EA0 tList;                           // 0x28
    bool b40;                               // 0x40
};
void sub_00000001408BF960(Item_140955EA0* pFirst, Item_140955EA0* pLast);   // 0x00000001408BF960
// iblis: differs the same function, seen through the types this unit names
Item_140955EA0* sub_0000000140956050(Item_140955EA0* pTo, Item_140955EA0* pFrom);   // 0x0000000140956050
// iblis: differs the same function, seen through the types this unit names

struct Vector_140955EA0
{
    Item_140955EA0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140955EA0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140955EA0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140955EA0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140955EA0* p, Item_140955EA0* pEnd, Item_140955EA0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140955EA0(static_cast<Item_140955EA0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140955EA0* const pNew = static_cast<Item_140955EA0*>(Allocate(nNew * sizeof(Item_140955EA0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001408BF960(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140955EA0* Add(Item_140955EA0* pFrom);
};

// 0x0000000140955EA0
Item_140955EA0* Vector_140955EA0::Add(Item_140955EA0* pFrom)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140955EA0* const pTo = pData + nSize;
    sub_0000000140956050(pTo, pFrom);
    ++nSize;
    return pTo;
}
