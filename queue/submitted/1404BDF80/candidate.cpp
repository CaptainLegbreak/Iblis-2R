// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1404BDF80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404BDF80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1404BDF80
{
    void* a00[5];                           // 0x00
};

struct Vector_1404BDF80
{
    Item_1404BDF80* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1404BDF80& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1404BDF80* p, Item_1404BDF80* pEnd, Item_1404BDF80* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1404BDF80(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1404BDF80* const pNew = static_cast<Item_1404BDF80*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1404BDF80), 16));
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
    void PushBack(const Item_1404BDF80& tValue);
};

// 0x00000001404BDF80
void Vector_1404BDF80::PushBack(const Item_1404BDF80& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1404BDF80* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1404BDF80(pData[nIndex]);
    else
        new (pTo) Item_1404BDF80(tValue);
    ++nSize;
}
