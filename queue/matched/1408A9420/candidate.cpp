// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_1408A9420
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Item_1408A9420
{
    char a00[0x80];                         // 0x00

    Item_1408A9420(Item_1408A9420&& t);   // 0x00000001408A90C0
};
void sub_00000001408A9920(Item_1408A9420* pFirst, Item_1408A9420* pLast);   // 0x00000001408A9920
// iblis: differs the same function, seen through the types this unit names

struct Vector_1408A9420
{
    Item_1408A9420* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A9420*>((IMemory_1408A9420**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408A9420* p, Item_1408A9420* pEnd, Item_1408A9420* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1408A9420(static_cast<Item_1408A9420&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408A9420* const pNew = static_cast<Item_1408A9420*>(Allocate(nNew * sizeof(Item_1408A9420), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001408A9920(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_1408A9420*>((IMemory_1408A9420**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Room(unsigned long long nWanted);
};

// 0x00000001408A9420
void Vector_1408A9420::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
