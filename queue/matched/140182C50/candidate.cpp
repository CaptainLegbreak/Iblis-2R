// iblis: std:c++17
// appends a copy of an element, which may be one of the table's own
#include <new>
struct IMemory_140182C50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140182C50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_140182C50
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    __forceinline ~Item_140182C50()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
};
Item_140182C50* Array_140183E50(Item_140182C50* pTo, const Item_140182C50* pFrom);   // 0x0000000140183E50

struct BufferArray_00000001415B0F60
{
    Item_140182C50* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140182C50* p, Item_140182C50* pEnd, Item_140182C50* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            Array_140183E50(pTo, p);
    }
    static __forceinline void DestroyRange(Item_140182C50* p, Item_140182C50* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140182C50();
    }
};
extern BufferArray_00000001415B0F60 g_0000000141E148B0;   // 0x0000000141E148B0
// iblis: differs the same global, seen through the types this unit names

__forceinline void Reserve_140182C50(BufferArray_00000001415B0F60& t, unsigned long long nWanted)
{
    if (nWanted > g_0000000141E148B0.nCapacity)
    {
        unsigned long long nNew = g_0000000141E148B0.nCapacity + g_0000000141E148B0.nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        g_0000000141E148B0.nCapacity = nNew;
        Item_140182C50* const pNew = static_cast<Item_140182C50*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140182C50), 16));
        BufferArray_00000001415B0F60::MoveRange(t.pData, t.pData + g_0000000141E148B0.nSize, pNew);
        BufferArray_00000001415B0F60::DestroyRange(t.pData, t.pData + g_0000000141E148B0.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x0000000140182C50
void sub_0000000140182C50(void* pThis, const Item_140182C50& tValue)
{
    BufferArray_00000001415B0F60& t = g_0000000141E148B0;
    const unsigned long long nIndex = &tValue - t.pData;
    if (g_0000000141E148B0.nSize == g_0000000141E148B0.nCapacity)
        Reserve_140182C50(t, g_0000000141E148B0.nCapacity + 1);
    Item_140182C50* const pTo = t.pData + g_0000000141E148B0.nSize;
    if (nIndex < g_0000000141E148B0.nSize)
        Array_140183E50(pTo, &t.pData[nIndex]);
    else
        Array_140183E50(pTo, &tValue);
    ++g_0000000141E148B0.nSize;
}
