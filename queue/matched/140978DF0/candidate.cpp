// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140978DF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct Item_140978DF0
{
    int a00[3];                             // 0x00
};

struct Vector_140978DF0
{
    Item_140978DF0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140978DF0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140978DF0*>((IMemory_140978DF0**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140978DF0* p, Item_140978DF0* pEnd, Item_140978DF0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140978DF0(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140978DF0* const pNew = static_cast<Item_140978DF0*>(Allocate(nNew * sizeof(Item_140978DF0), 1));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140978DF0*>((IMemory_140978DF0**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_140978DF0& tValue);
};

// 0x0000000140978DF0
void Vector_140978DF0::PushBack(const Item_140978DF0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140978DF0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140978DF0(pData[nIndex]);
    else
        new (pTo) Item_140978DF0(tValue);
    ++nSize;
}
