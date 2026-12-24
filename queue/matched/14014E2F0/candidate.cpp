// iblis: std:c++17
// appends a copy of an element, which may be one of the table's own
#include <new>
struct IMemory_14014E2F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14014E2F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14014E2F0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    __forceinline ~Item_14014E2F0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
};
Item_14014E2F0* Array_14014F4F0(Item_14014E2F0* pTo, const Item_14014E2F0* pFrom);   // 0x000000014014F4F0

struct BufferArray_00000001415227E0
{
    Item_14014E2F0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_14014E2F0* p, Item_14014E2F0* pEnd, Item_14014E2F0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            Array_14014F4F0(pTo, p);
    }
    static __forceinline void DestroyRange(Item_14014E2F0* p, Item_14014E2F0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14014E2F0();
    }
};
extern BufferArray_00000001415227E0 g_0000000141D25630;   // 0x0000000141D25630

__forceinline void Reserve_14014E2F0(BufferArray_00000001415227E0& t, unsigned long long nWanted)
{
    if (nWanted > g_0000000141D25630.nCapacity)
    {
        unsigned long long nNew = g_0000000141D25630.nCapacity + g_0000000141D25630.nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        g_0000000141D25630.nCapacity = nNew;
        Item_14014E2F0* const pNew = static_cast<Item_14014E2F0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14014E2F0), 16));
        BufferArray_00000001415227E0::MoveRange(t.pData, t.pData + g_0000000141D25630.nSize, pNew);
        BufferArray_00000001415227E0::DestroyRange(t.pData, t.pData + g_0000000141D25630.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x000000014014E2F0
void sub_000000014014E2F0(void* pThis, const Item_14014E2F0& tValue)
{
    BufferArray_00000001415227E0& t = g_0000000141D25630;
    const unsigned long long nIndex = &tValue - t.pData;
    if (g_0000000141D25630.nSize == g_0000000141D25630.nCapacity)
        Reserve_14014E2F0(t, g_0000000141D25630.nCapacity + 1);
    Item_14014E2F0* const pTo = t.pData + g_0000000141D25630.nSize;
    if (nIndex < g_0000000141D25630.nSize)
        Array_14014F4F0(pTo, &t.pData[nIndex]);
    else
        Array_14014F4F0(pTo, &tValue);
    ++g_0000000141D25630.nSize;
}
