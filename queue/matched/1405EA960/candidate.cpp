// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1405EA960
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405EA960* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1405EA960
{
    void* a00[15];                          // 0x00
};

struct Vector_1405EA960
{
    Item_1405EA960* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1405EA960* pTo, Item_1405EA960* p, unsigned long long n)
    {
        Item_1405EA960* const pEnd = p + n;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1405EA960(*p);
    }
};
extern Vector_1405EA960 g_0000000141A49640;   // 0x0000000141A49640
// iblis: differs the same global, seen through the types this unit names

__forceinline void Reserve_1405EA960(Vector_1405EA960& t, unsigned long long nWanted)
{
    if (nWanted > g_0000000141A49640.nCapacity)
    {
        unsigned long long nNew = g_0000000141A49640.nCapacity + g_0000000141A49640.nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        g_0000000141A49640.nCapacity = nNew;
        Item_1405EA960* const pNew = static_cast<Item_1405EA960*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1405EA960), 16));
        Vector_1405EA960::MoveRange(pNew, t.pData, g_0000000141A49640.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x00000001405EA960
void sub_00000001405EA960(void* pThis, const Item_1405EA960& tValue)
{
    Vector_1405EA960& t = g_0000000141A49640;
    const unsigned long long nIndex = &tValue - t.pData;
    if (g_0000000141A49640.nSize == g_0000000141A49640.nCapacity)
        Reserve_1405EA960(t, g_0000000141A49640.nCapacity + 1);
    Item_1405EA960* const pTo = t.pData + g_0000000141A49640.nSize;
    if (nIndex < g_0000000141A49640.nSize)
        new (pTo) Item_1405EA960(t.pData[nIndex]);
    else
        new (pTo) Item_1405EA960(tValue);
    ++g_0000000141A49640.nSize;
}
