// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_14011AD90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14011AD90* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14011AD90
{
    void* a00[33];                          // 0x00

    Item_14011AD90(const Item_14011AD90& t);   // 0x00000001400867D0
};
void sub_0000000140085EA0(Item_14011AD90* pFirst, Item_14011AD90* pLast);   // 0x0000000140085EA0
// iblis: differs the same function, seen through the types this unit names

struct Vector_14011AD90
{
    Item_14011AD90* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14011AD90& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_14011AD90* p, Item_14011AD90* pEnd, Item_14011AD90* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_14011AD90(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14011AD90* const pNew = static_cast<Item_14011AD90*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14011AD90), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_0000000140085EA0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_14011AD90& tValue);
};

// 0x000000014011AD90
void Vector_14011AD90::PushBack(const Item_14011AD90& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14011AD90* pAt = pData + nSize;
    Item_14011AD90*& pTo = pAt;
    const Item_14011AD90* const pFrom = nIndex < nSize ? pData + nIndex : &tValue;
    new (pTo) Item_14011AD90(*pFrom);
    ++nSize;
}
