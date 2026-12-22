// iblis: std:c++17
// sets the length of the array; new elements are empty
#include <new>
struct IMemory_1402BD400
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1402BD400
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1402BD400* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1402BD400* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

#include <string.h>
struct Item_1402BD400
{
    int n00 = 0;                            // 0x00
    int n04 = 0;                            // 0x04
    int n08 = 0xFFFF;                       // 0x08
    short n0C = 0;                          // 0x0C
    short a0E[6] = {};                      // 0x0E
    short n1A;                              // 0x1A
};

struct Vector_1402BD400
{
    Item_1402BD400* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1402BD400* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1402BD400*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1402BD400**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1402BD400* p, Item_1402BD400* pEnd, Item_1402BD400* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1402BD400(static_cast<Item_1402BD400&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1402BD400* const pNew = static_cast<Item_1402BD400*>(Allocate(nNew * sizeof(Item_1402BD400), 16));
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
    __forceinline void Erase(Item_1402BD400* pFirst, Item_1402BD400* pLast)
    {
        if (pFirst != pLast)
        {
            const unsigned long long nBytes = (pData + nSize - pLast) * sizeof(Item_1402BD400);
            memmove(pFirst, pLast, nBytes);
            nSize = reinterpret_cast<Item_1402BD400*>(reinterpret_cast<char*>(pFirst) + nBytes) - pData;
        }
    }
    void Resize(unsigned long long nCount);
};

// 0x00000001402BD400
void Vector_1402BD400::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
        Erase(pData + nCount, pData + nSize);
    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
        for (Item_1402BD400 *p = pData + nSize, *pEnd = pData + nCount; p != pEnd; ++p)
            new (p) Item_1402BD400();
        nSize = nCount;
    }
}
