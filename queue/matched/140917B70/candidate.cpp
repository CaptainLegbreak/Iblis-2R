// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_140917B70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct Item_140917B70
{
    int x;
    int y;
};

struct Vector_140917B70
{
    Item_140917B70* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140917B70*>((IMemory_140917B70**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140917B70* p, Item_140917B70* pEnd, Item_140917B70* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140917B70(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140917B70* const pNew = static_cast<Item_140917B70*>(Allocate(nNew * sizeof(Item_140917B70), 4));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140917B70*>((IMemory_140917B70**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140917B70* Add();
};

// 0x0000000140917B70
Item_140917B70* Vector_140917B70::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140917B70* const pTo = pData + nSize;
    new (pTo) Item_140917B70();
    ++nSize;
    return pTo;
}
