// Opens a gap for one element at a place in the array, growing the storage when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Item_140282230
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140282230
{
    Item_140282230* pFirst;                 // 0x00
    Item_140282230* pAssign;                // 0x08
    Item_140282230* pLast;                  // 0x10
};

struct Array_140077310;
void* sub_0000000140077310(Array_140077310* pThis, unsigned long long nRequired);   // 0x0000000140077310

struct Vector_140282230
{
    Item_140282230* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140282230* CopyRange(Item_140282230* p, Item_140282230* pEnd, Item_140282230* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140282230* pFirst, Item_140282230* pLast, Item_140282230* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140282230 InsertGap(Item_140282230* pWhere);
};

// 0x0000000140282230
Gap_140282230 Vector_140282230::InsertGap(Item_140282230* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140282230 tGap;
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
        Item_140282230* const pNew = static_cast<Item_140282230*>(sub_0000000140077310(reinterpret_cast<Array_140077310*>(this), nSize));
        Item_140282230* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140282230* const pAfter = pFirst + nCount;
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
