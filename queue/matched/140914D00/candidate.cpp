// iblis: std:c++17
// writes through to the end of a vector
#include <new>
struct IMemory_140914D00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140914D00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_140914D00
{
    void* p00;                              // 0x00
};

struct Vector_140914D00
{
    Item_140914D00* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140914D00& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_140914D00* p, Item_140914D00* pEnd, Item_140914D00* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140914D00(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140914D00* const pNew = static_cast<Item_140914D00*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140914D00), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_140914D00& tValue);
};

__forceinline void Vector_140914D00::PushBack(const Item_140914D00& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140914D00* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140914D00(pData[nIndex]);
    else
        new (pTo) Item_140914D00(tValue);
    ++nSize;
}
// writes through to the end of a vector
struct Inserter_140914D00
{
    Vector_140914D00* pVector;             // 0x00

    Inserter_140914D00& operator=(const Item_140914D00& tValue);
};

// 0x0000000140914D00
Inserter_140914D00& Inserter_140914D00::operator=(const Item_140914D00& tValue)
{
    pVector->PushBack(tValue);
    return *this;
}
