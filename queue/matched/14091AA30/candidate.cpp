// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_14091AA30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct Item_14091AA30
{
    char a00[0x80];                         // 0x00

    Item_14091AA30(Item_14091AA30&& t);   // 0x000000014091A6D0
};
void sub_000000014091AF30(Item_14091AA30* pFirst, Item_14091AA30* pLast);   // 0x000000014091AF30
// iblis: differs the same function, seen through the types this unit names

struct Vector_14091AA30
{
    Item_14091AA30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_14091AA30*>((IMemory_14091AA30**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14091AA30* p, Item_14091AA30* pEnd, Item_14091AA30* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_14091AA30(static_cast<Item_14091AA30&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14091AA30* const pNew = static_cast<Item_14091AA30*>(Allocate(nNew * sizeof(Item_14091AA30), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_000000014091AF30(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_14091AA30*>((IMemory_14091AA30**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Room(unsigned long long nWanted);
};

// 0x000000014091AA30
void Vector_14091AA30::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
