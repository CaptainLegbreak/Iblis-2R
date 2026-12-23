// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_140918000
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct Slots_140918000
{
    void** pItems;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[4];                         // 0x18

    __forceinline Slots_140918000()
    {
        nCount = 0;
        pItems = aRoom;
        *reinterpret_cast<unsigned long long*>(&pItems + 2) = 0x8000000000000004;
    }
    __forceinline Slots_140918000(Slots_140918000&& t) { sub_0000000140918F70(&t); }
    void sub_0000000140918F70(Slots_140918000* pOther);   // 0x0000000140918F70
};
struct Item_140918000
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    Slots_140918000 tSlots;                         // 0x10
    int n48;                                // 0x48
};
void sub_00000001408F5B10(Item_140918000* pFirst, Item_140918000* pLast);   // 0x00000001408F5B10
// iblis: differs the same function, seen through the types this unit names

struct Vector_140918000
{
    Item_140918000* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140918000*>((IMemory_140918000**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140918000* p, Item_140918000* pEnd, Item_140918000* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140918000(static_cast<Item_140918000&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140918000* const pNew = static_cast<Item_140918000*>(Allocate(nNew * sizeof(Item_140918000), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001408F5B10(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140918000*>((IMemory_140918000**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140918000* Add();
};

// 0x0000000140918000
Item_140918000* Vector_140918000::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140918000* const pTo = pData + nSize;
    new (pTo) Item_140918000();
    ++nSize;
    return pTo;
}
