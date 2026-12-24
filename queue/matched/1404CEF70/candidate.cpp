// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1404CEF70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404CEF70* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Array_1404C6710;
void* sub_00000001404C6710(Array_1404C6710* pArray, unsigned long long nRequired);   // 0x00000001404C6710

// What an element holds after its first eight bytes.
struct Body_1404CEF70
{
    void* a[0x55];

    Body_1404CEF70(Body_1404CEF70&& tOther);   // 0x00000001404C9D90
    ~Body_1404CEF70();   // 0x00000001404C1DC0
};
struct Item_1404CEF70
{
    void* p00;                              // 0x00
    Body_1404CEF70 t08;                            // 0x08

    Item_1404CEF70(Item_1404CEF70&& tOther) : p00(tOther.p00), t08(static_cast<Body_1404CEF70&&>(tOther.t08)) {}
    void MoveFrom(Item_1404CEF70& tOther);   // 0x00000001404CAB50
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404CEF70
{
    Item_1404CEF70* pFirst;                           // 0x00
    Item_1404CEF70* pAssign;                          // 0x08
    Item_1404CEF70* pLast;                            // 0x10
};

struct Vector_1404CEF70
{
    Item_1404CEF70* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void DestroyRange(Item_1404CEF70* p, Item_1404CEF70* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1404CEF70();
    }
    static __forceinline Item_1404CEF70* CopyRange(Item_1404CEF70* p, Item_1404CEF70* pEnd, Item_1404CEF70* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
        {
            Item_1404CEF70& tFrom = *p;
            new (pTo) Item_1404CEF70(static_cast<Item_1404CEF70&&>(tFrom));
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1404CEF70* pFirst, Item_1404CEF70* pLast, Item_1404CEF70* pTo)
    {
        while (pLast != pFirst)
            (--pTo)->MoveFrom(*--pLast);
    }
    Gap_1404CEF70 InsertGap(Item_1404CEF70* pWhere, unsigned long long nWanted);
};

// 0x00000001404CEF70
Gap_1404CEF70 Vector_1404CEF70::InsertGap(Item_1404CEF70* pWhere, unsigned long long nWanted)
{ Item_1404CEF70*& l_pWhere = pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1404CEF70 tGap;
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
        Item_1404CEF70* const pNew = static_cast<Item_1404CEF70*>(sub_00000001404C6710(reinterpret_cast<Array_1404C6710*>(this), nNew));
        Item_1404CEF70* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_1404CEF70* const pAfter = pFirst + nCount;
        for (Item_1404CEF70 *p = l_pWhere, *pEnd = pData + nOld, *pTo = pAfter; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1404CEF70(static_cast<Item_1404CEF70&&>(*p));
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
