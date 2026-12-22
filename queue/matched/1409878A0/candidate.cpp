// iblis: std:c++17
// writes through to the end of a vector
#include <new>
struct IMemory_1409878A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1409878A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1409878A0
{
    void* p00;                              // 0x00
};

struct Vector_1409878A0
{
    Item_1409878A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1409878A0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1409878A0* p, Item_1409878A0* pEnd, Item_1409878A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1409878A0(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1409878A0* const pNew = static_cast<Item_1409878A0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1409878A0), 16));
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
    __forceinline void PushBack(const Item_1409878A0& tValue);
};

__forceinline void Vector_1409878A0::PushBack(const Item_1409878A0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1409878A0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1409878A0(pData[nIndex]);
    else
        new (pTo) Item_1409878A0(tValue);
    ++nSize;
}
// writes through to the end of a vector
struct Inserter_1409878A0
{
    Vector_1409878A0* pVector;             // 0x00

    Inserter_1409878A0& operator=(const Item_1409878A0& tValue);
};

// 0x00000001409878A0
Inserter_1409878A0& Inserter_1409878A0::operator=(const Item_1409878A0& tValue)
{
    pVector->PushBack(tValue);
    return *this;
}
