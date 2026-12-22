// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_140105200
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140105200
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140105200* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140105200* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct List_140105200
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void sub_0000000140105830(List_140105200* pOther);   // 0x0000000140105830
    __forceinline List_140105200() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_140105200(List_140105200&& t) : List_140105200() { sub_0000000140105830(&t); }
    __forceinline ~List_140105200()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
};
struct Item_140105200
{
    int n00;                                // 0x00
    List_140105200 tList;                           // 0x08

    __forceinline Item_140105200(Item_140105200&& t) : n00(t.n00), tList(static_cast<List_140105200&&>(t.tList)) {}
};

struct Vector_140105200
{
    Item_140105200* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140105200* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140105200*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140105200**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140105200* p, Item_140105200* pEnd, Item_140105200* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140105200(static_cast<Item_140105200&&>(*p));
    }
};
static Vector_140105200 g_0000000141E12208;   // 0x0000000141E12208

__forceinline void Reserve_140105200(Vector_140105200& t, unsigned long long nWanted)
{
    if (nWanted > g_0000000141E12208.nCapacity)
    {
        unsigned long long nNew = g_0000000141E12208.nCapacity / 2 + g_0000000141E12208.nCapacity;
        if (nNew < nWanted)
            nNew = nWanted;
        g_0000000141E12208.nCapacity = nNew;
        Item_140105200* const pNew = static_cast<Item_140105200*>(Vector_140105200::Allocate(nNew * sizeof(Item_140105200), 16));
        Vector_140105200::MoveRange(t.pData, t.pData + g_0000000141E12208.nSize, pNew);
        for (Item_140105200 *pEnd = t.pData + g_0000000141E12208.nSize, *p = t.pData; p != pEnd; ++p)
            p->~Item_140105200();
        void* const pMemory = t.pData;
        if (!t.bNotOwned)
            sub_0000000140BB4BD0()->Free(pMemory);
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x0000000140105200
void sub_0000000140105200(void* pThis, unsigned long long nWanted)
{
    Vector_140105200& t = g_0000000141E12208;
    Reserve_140105200(t, nWanted);
}
