// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_14053DAC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14053DAC0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14053DAC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14053DAC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct First_14053DAC0
{
    void* a00[3];                           // 0x00

    First_14053DAC0(First_14053DAC0&& t);   // 0x000000014053A230
};
struct Second_14053DAC0
{
    void* a00[3];                           // 0x00

    Second_14053DAC0(Second_14053DAC0&& t);   // 0x000000014053A110
};
void sub_000000014052A370(void* pOwner);   // 0x000000014052A370
// iblis: differs the same function, seen through the types this unit names
struct Part2_14053DAC0
{
    Second_14053DAC0 tSecond;                       // 0x00
    bool b40;                               // 0x18

    __forceinline Part2_14053DAC0(Part2_14053DAC0&& t) : tSecond(static_cast<Second_14053DAC0&&>(t.tSecond)), b40(t.b40) {}
};
struct Part1_14053DAC0
{
    First_14053DAC0 tFirst;                         // 0x00
    bool b20;                               // 0x18
    Part2_14053DAC0 t28;                            // 0x20

    __forceinline Part1_14053DAC0(Part1_14053DAC0&& t) : tFirst(static_cast<First_14053DAC0&&>(t.tFirst)), b20(t.b20), t28(static_cast<Part2_14053DAC0&&>(t.t28)) {}
};
struct Item_14053DAC0
{
    void* p00;                              // 0x00
    Part1_14053DAC0 t08;                            // 0x08

    Item_14053DAC0(Item_14053DAC0&& t) = default;
    __forceinline ~Item_14053DAC0() { sub_000000014052A370(reinterpret_cast<void**>(this) + 1); }
};
Item_14053DAC0* sub_0000000140538340(Item_14053DAC0* pFirst, Item_14053DAC0* pLast, Item_14053DAC0* pTo);   // 0x0000000140538340
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140539310(Item_14053DAC0* pTo, Item_14053DAC0* pFrom);   // 0x0000000140539310

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14053DAC0
{
    Item_14053DAC0* pFirst;                           // 0x00
    Item_14053DAC0* pAssign;                          // 0x08
    Item_14053DAC0* pLast;                            // 0x10
};

struct Vector_14053DAC0
{
    Item_14053DAC0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14053DAC0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14053DAC0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14053DAC0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_14053DAC0* p, Item_14053DAC0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14053DAC0();
    }
    static __forceinline Item_14053DAC0* MoveRange(Item_14053DAC0* p, Item_14053DAC0* pEnd, Item_14053DAC0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14053DAC0(static_cast<Item_14053DAC0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14053DAC0* pFirst, Item_14053DAC0* pLast, Item_14053DAC0* pTo)
    {
        while (pLast != pFirst)
            sub_0000000140539310(--pTo, --pLast);
    }
    Gap_14053DAC0 InsertGap(Item_14053DAC0* pWhere, unsigned long long nWanted);
};

// 0x000000014053DAC0
Gap_14053DAC0 Vector_14053DAC0::InsertGap(Item_14053DAC0* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_14053DAC0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nWas = nSize;
    const unsigned long long& nOld = nWas;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140538340(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Item_14053DAC0* const pNew = static_cast<Item_14053DAC0*>(Allocate(nNew * sizeof(Item_14053DAC0), 16));
        Item_14053DAC0* const pFirst = sub_0000000140538340(pData, pWhere, pNew);
        Item_14053DAC0* const pAfter = pFirst + nCount;
        sub_0000000140538340(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
