// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_1408A6390
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Slots_1408A6390
{
    void** pItems;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[4];                         // 0x18

    __forceinline Slots_1408A6390()
    {
        nCount = 0;
        pItems = aRoom;
        *reinterpret_cast<unsigned long long*>(&pItems + 2) = 0x8000000000000004;
    }
    __forceinline Slots_1408A6390(Slots_1408A6390&& t) { sub_00000001408A7960(&t); }
    void sub_00000001408A7960(Slots_1408A6390* pOther);   // 0x00000001408A7960
};
struct Item_1408A6390
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    bool b08;                               // 0x08
    Slots_1408A6390 tSlots;                         // 0x10
    int n48;                                // 0x48
};
void sub_00000001408846E0(Item_1408A6390* pFirst, Item_1408A6390* pLast);   // 0x00000001408846E0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1408A6390
{
    Item_1408A6390* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A6390*>((IMemory_1408A6390**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408A6390* p, Item_1408A6390* pEnd, Item_1408A6390* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408A6390(static_cast<Item_1408A6390&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408A6390* const pNew = static_cast<Item_1408A6390*>(Allocate(nNew * sizeof(Item_1408A6390), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001408846E0(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_1408A6390*>((IMemory_1408A6390**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1408A6390* Add();
};

// 0x00000001408A6390
Item_1408A6390* Vector_1408A6390::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408A6390* const pTo = pData + nSize;
    new (pTo) Item_1408A6390();
    ++nSize;
    return pTo;
}
