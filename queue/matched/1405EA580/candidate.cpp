// iblis: std:c++17
// adds a pointer to the list kept for the whole program, when there is one to add
#include <new>
struct IMemory_1405EA580
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405EA580* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1405EA580
{
    void* p00;                              // 0x00
};

struct Vector_1405EA580
{
    Item_1405EA580* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1405EA580& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1405EA580* p, Item_1405EA580* pEnd, Item_1405EA580* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1405EA580(static_cast<Item_1405EA580&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1405EA580* const pNew = static_cast<Item_1405EA580*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1405EA580), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_1405EA580& tValue);
};

__forceinline void Vector_1405EA580::PushBack(const Item_1405EA580& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1405EA580* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1405EA580(pData[nIndex]);
    else
        new (pTo) Item_1405EA580(tValue);
    ++nSize;
}

extern Vector_1405EA580 g_0000000141A455F0;   // 0x0000000141A455F0
// iblis: differs the same global, seen as the array it is

// 0x00000001405EA580
void AddItemUnlessNull(void* pItem)
{
    if (!pItem)
        return;
    g_0000000141A455F0.PushBack(reinterpret_cast<const Item_1405EA580&>(pItem));
}
