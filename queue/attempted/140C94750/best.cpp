// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140C94750
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140C94750* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_140C94750
{
    int n00;                                // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C94750
{
    Item_140C94750* pFirst;                           // 0x00
    Item_140C94750* pAssign;                          // 0x08
    Item_140C94750* pLast;                            // 0x10
};

struct Vector_140C94750
{
    Item_140C94750* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140C94750* CopyRange(Item_140C94750* p, Item_140C94750* pEnd, Item_140C94750* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140C94750* pFirst, Item_140C94750* pLast, Item_140C94750* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140C94750 InsertGap(Item_140C94750* pWhere, unsigned long long nCount);
};

// 0x0000000140C94750
Gap_140C94750 Vector_140C94750::InsertGap(Item_140C94750* pWhere, unsigned long long nCount)
{
    Gap_140C94750 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            CopyRange(pWhere, pData + nOld, pData + (nIndex + nCount));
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
        Item_140C94750* const pNew = static_cast<Item_140C94750*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140C94750), 16));
        Item_140C94750* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140C94750* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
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
// attempt 2
