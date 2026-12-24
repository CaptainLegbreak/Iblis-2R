// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1404CF220
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404CF220
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404CF220* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404CF220* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct First_1404CF220
{
    void* a00[3];                           // 0x00

    First_1404CF220(First_1404CF220&& t);   // 0x00000001404CB990
};
struct Second_1404CF220
{
    void* a00[3];                           // 0x00

    Second_1404CF220(Second_1404CF220&& t);   // 0x00000001404CB870
};
void sub_00000001404BBA90(void* pOwner);   // 0x00000001404BBA90
// iblis: differs the same function, seen through the types this unit names
struct Part2_1404CF220
{
    Second_1404CF220 tSecond;                       // 0x00
    bool b40;                               // 0x18

    __forceinline Part2_1404CF220(Part2_1404CF220&& t) : tSecond(static_cast<Second_1404CF220&&>(t.tSecond)), b40(t.b40) {}
};
struct Part1_1404CF220
{
    First_1404CF220 tFirst;                         // 0x00
    bool b20;                               // 0x18
    Part2_1404CF220 t28;                            // 0x20

    __forceinline Part1_1404CF220(Part1_1404CF220&& t) : tFirst(static_cast<First_1404CF220&&>(t.tFirst)), b20(t.b20), t28(static_cast<Part2_1404CF220&&>(t.t28)) {}
};
struct Item_1404CF220
{
    void* p00;                              // 0x00
    Part1_1404CF220 t08;                            // 0x08

    Item_1404CF220(Item_1404CF220&& t) = default;
    __forceinline ~Item_1404CF220() { sub_00000001404BBA90(reinterpret_cast<void**>(this) + 1); }
};
Item_1404CF220* sub_00000001404C9AA0(Item_1404CF220* pFirst, Item_1404CF220* pLast, Item_1404CF220* pTo);   // 0x00000001404C9AA0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001404CAA70(Item_1404CF220* pTo, Item_1404CF220* pFrom);   // 0x00000001404CAA70

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404CF220
{
    Item_1404CF220* pFirst;                           // 0x00
    Item_1404CF220* pAssign;                          // 0x08
    Item_1404CF220* pLast;                            // 0x10
};

struct Vector_1404CF220
{
    Item_1404CF220* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404CF220* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404CF220*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404CF220**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1404CF220* p, Item_1404CF220* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1404CF220();
    }
    static __forceinline Item_1404CF220* MoveRange(Item_1404CF220* p, Item_1404CF220* pEnd, Item_1404CF220* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1404CF220(static_cast<Item_1404CF220&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1404CF220* pFirst, Item_1404CF220* pLast, Item_1404CF220* pTo)
    {
        while (pLast != pFirst)
            sub_00000001404CAA70(--pTo, --pLast);
    }
    Gap_1404CF220 InsertGap(Item_1404CF220* pWhere, unsigned long long nWanted);
};

// 0x00000001404CF220
Gap_1404CF220 Vector_1404CF220::InsertGap(Item_1404CF220* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1404CF220 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nWas = nSize;
    const unsigned long long& nOld = nWas;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_00000001404C9AA0(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            MoveRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        const unsigned long long nGrown = nCapacity + nCapacity / 2;
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Item_1404CF220* const pNew = static_cast<Item_1404CF220*>(Allocate(nNew * sizeof(Item_1404CF220), 16));
        Item_1404CF220* const pFirst = sub_00000001404C9AA0(pData, pWhere, pNew);
        Item_1404CF220* const pAfter = pFirst + nCount;
        sub_00000001404C9AA0(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
