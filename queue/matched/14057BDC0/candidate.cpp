// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_14057BDC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14057BDC0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14057BDC0
{
    void* a00[15];                          // 0x00
};

struct Vector_14057BDC0
{
    Item_14057BDC0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_14057BDC0* pTo, Item_14057BDC0* p, unsigned long long n)
    {
        Item_14057BDC0* const pEnd = p + n;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14057BDC0(*p);
    }
};
extern Vector_14057BDC0 g_000000014195A450;   // 0x000000014195A450

__forceinline void Reserve_14057BDC0(Vector_14057BDC0& t, unsigned long long nWanted)
{
    if (nWanted > g_000000014195A450.nCapacity)
    {
        unsigned long long nNew = g_000000014195A450.nCapacity + g_000000014195A450.nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        g_000000014195A450.nCapacity = nNew;
        Item_14057BDC0* const pNew = static_cast<Item_14057BDC0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14057BDC0), 16));
        Vector_14057BDC0::MoveRange(pNew, t.pData, g_000000014195A450.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x000000014057BDC0
void sub_000000014057BDC0(void* pThis, const Item_14057BDC0& tValue)
{
    Vector_14057BDC0& t = g_000000014195A450;
    const unsigned long long nIndex = &tValue - t.pData;
    if (g_000000014195A450.nSize == g_000000014195A450.nCapacity)
        Reserve_14057BDC0(t, g_000000014195A450.nCapacity + 1);
    Item_14057BDC0* const pTo = t.pData + g_000000014195A450.nSize;
    if (nIndex < g_000000014195A450.nSize)
        new (pTo) Item_14057BDC0(t.pData[nIndex]);
    else
        new (pTo) Item_14057BDC0(tValue);
    ++g_000000014195A450.nSize;
}
