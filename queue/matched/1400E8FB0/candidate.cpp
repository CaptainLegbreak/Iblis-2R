// Opens a gap for some elements at a place in the array, growing the storage when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Item_1400E8FB0
{
    unsigned char n00;                      // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400E8FB0
{
    Item_1400E8FB0* pFirst;                 // 0x00
    Item_1400E8FB0* pAssign;                // 0x08
    Item_1400E8FB0* pLast;                  // 0x10
};

struct Array_1400E8220;
void* sub_00000001400E8220(Array_1400E8220* pThis, unsigned long long nRequired);   // 0x00000001400E8220

struct Vector_1400E8FB0
{
    Item_1400E8FB0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1400E8FB0* CopyRange(Item_1400E8FB0* p, Item_1400E8FB0* pEnd, Item_1400E8FB0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1400E8FB0* pFirst, Item_1400E8FB0* pLast, Item_1400E8FB0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1400E8FB0 InsertGap(Item_1400E8FB0* pWhere, unsigned long long nCount);
};

// 0x00000001400E8FB0
Gap_1400E8FB0 Vector_1400E8FB0::InsertGap(Item_1400E8FB0* pWhere, unsigned long long nCount)
{
    Gap_1400E8FB0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    if (nSize <= nCapacity)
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
        Item_1400E8FB0* const pNew = static_cast<Item_1400E8FB0*>(sub_00000001400E8220(reinterpret_cast<Array_1400E8220*>(this), nSize));
        Item_1400E8FB0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1400E8FB0* const pAfter = pFirst + nCount;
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
