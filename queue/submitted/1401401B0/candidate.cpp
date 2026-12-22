// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1401401B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1401401B0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1401401B0
{
    void* a00[33];                          // 0x00

    Item_1401401B0(const Item_1401401B0& t);   // 0x0000000140096E20
};
void sub_00000001400964F0(Item_1401401B0* pFirst, Item_1401401B0* pLast);   // 0x00000001400964F0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1401401B0
{
    Item_1401401B0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1401401B0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1401401B0* p, Item_1401401B0* pEnd, Item_1401401B0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1401401B0(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1401401B0* const pNew = static_cast<Item_1401401B0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1401401B0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001400964F0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1401401B0& tValue);
};

// 0x00000001401401B0
void Vector_1401401B0::PushBack(const Item_1401401B0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1401401B0* pAt = pData + nSize;
    Item_1401401B0*& pTo = pAt;
    const Item_1401401B0* const pFrom = nIndex < nSize ? pData + nIndex : &tValue;
    new (pTo) Item_1401401B0(*pFrom);
    ++nSize;
}
