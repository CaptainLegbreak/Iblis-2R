// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_1400E8B50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1400E8B50
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1400E8B50* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1400E8B50* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct List_1400E8B50
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void sub_00000001400E9180(List_1400E8B50* pOther);   // 0x00000001400E9180
    __forceinline List_1400E8B50() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_1400E8B50(List_1400E8B50&& t) : List_1400E8B50() { sub_00000001400E9180(&t); }
    __forceinline ~List_1400E8B50()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
};
struct Item_1400E8B50
{
    int n00;                                // 0x00
    List_1400E8B50 tList;                           // 0x08

    __forceinline Item_1400E8B50(Item_1400E8B50&& t) : n00(t.n00), tList(static_cast<List_1400E8B50&&>(t.tList)) {}
};

struct Vector_1400E8B50
{
    Item_1400E8B50* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1400E8B50* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1400E8B50*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1400E8B50**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1400E8B50* p, Item_1400E8B50* pEnd, Item_1400E8B50* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1400E8B50(static_cast<Item_1400E8B50&&>(*p));
    }
};
static Vector_1400E8B50 g_0000000141D22FC8;   // 0x0000000141D22FC8

__forceinline void Reserve_1400E8B50(Vector_1400E8B50& t, unsigned long long nWanted)
{
    if (nWanted > g_0000000141D22FC8.nCapacity)
    {
        unsigned long long nNew = g_0000000141D22FC8.nCapacity / 2 + g_0000000141D22FC8.nCapacity;
        if (nNew < nWanted)
            nNew = nWanted;
        g_0000000141D22FC8.nCapacity = nNew;
        Item_1400E8B50* const pNew = static_cast<Item_1400E8B50*>(Vector_1400E8B50::Allocate(nNew * sizeof(Item_1400E8B50), 16));
        Vector_1400E8B50::MoveRange(t.pData, t.pData + g_0000000141D22FC8.nSize, pNew);
        for (Item_1400E8B50 *pEnd = t.pData + g_0000000141D22FC8.nSize, *p = t.pData; p != pEnd; ++p)
            p->~Item_1400E8B50();
        void* const pMemory = t.pData;
        if (!t.bNotOwned)
            sub_0000000140B3AC60()->Free(pMemory);
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x00000001400E8B50
void sub_00000001400E8B50(void* pThis, unsigned long long nWanted)
{
    Vector_1400E8B50& t = g_0000000141D22FC8;
    Reserve_1400E8B50(t, nWanted);
}
