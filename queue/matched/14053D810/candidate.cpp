// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_14053D810
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14053D810* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Array_140534FB0;
void* sub_0000000140534FB0(Array_140534FB0* pArray, unsigned long long nRequired);   // 0x0000000140534FB0

// What an element holds after its first eight bytes.
struct Body_14053D810
{
    void* a[0x55];

    Body_14053D810(Body_14053D810&& tOther);   // 0x0000000140538630
    ~Body_14053D810();   // 0x0000000140530660
};
struct Item_14053D810
{
    void* p00;                              // 0x00
    Body_14053D810 t08;                            // 0x08

    Item_14053D810(Item_14053D810&& tOther) : p00(tOther.p00), t08(static_cast<Body_14053D810&&>(tOther.t08)) {}
    void MoveFrom(Item_14053D810& tOther);   // 0x00000001405393F0
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14053D810
{
    Item_14053D810* pFirst;                           // 0x00
    Item_14053D810* pAssign;                          // 0x08
    Item_14053D810* pLast;                            // 0x10
};

struct Vector_14053D810
{
    Item_14053D810* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void DestroyRange(Item_14053D810* p, Item_14053D810* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14053D810();
    }
    static __forceinline Item_14053D810* CopyRange(Item_14053D810* p, Item_14053D810* pEnd, Item_14053D810* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
        {
            Item_14053D810& tFrom = *p;
            new (pTo) Item_14053D810(static_cast<Item_14053D810&&>(tFrom));
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14053D810* pFirst, Item_14053D810* pLast, Item_14053D810* pTo)
    {
        while (pLast != pFirst)
            (--pTo)->MoveFrom(*--pLast);
    }
    Gap_14053D810 InsertGap(Item_14053D810* pWhere, unsigned long long nWanted);
};

// 0x000000014053D810
Gap_14053D810 Vector_14053D810::InsertGap(Item_14053D810* pWhere, unsigned long long nWanted)
{ Item_14053D810*& l_pWhere = pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_14053D810 tGap;
    const unsigned long long nIndex = l_pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(l_pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = l_pWhere;
            tGap.pAssign = l_pWhere + nCount;
            tGap.pLast = l_pWhere + nCount;
        }
        else
        {
            CopyRange(l_pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = l_pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Item_14053D810* const pNew = static_cast<Item_14053D810*>(sub_0000000140534FB0(reinterpret_cast<Array_140534FB0*>(this), nNew));
        Item_14053D810* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_14053D810* const pAfter = pFirst + nCount;
        for (Item_14053D810 *p = l_pWhere, *pEnd = pData + nOld, *pTo = pAfter; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14053D810(static_cast<Item_14053D810&&>(*p));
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
