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

struct Item_140866560
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    __forceinline Item_140866560& operator=(const Item_140866560& t)
    {
        p00 = t.p00;
        p08 = t.p08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140866560
{
    Item_140866560* pFirst;                 // 0x00
    Item_140866560* pAssign;                // 0x08
    Item_140866560* pLast;                  // 0x10
};

struct Array_140077310;
void* sub_0000000140077310(Array_140077310* pThis, unsigned long long nRequired);   // 0x0000000140077310

struct Vector_140866560
{
    Item_140866560* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140866560* CopyRange(Item_140866560* p, Item_140866560* pEnd, Item_140866560* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_140866560* CopyTail(Item_140866560* const& pIn, Item_140866560* pEnd, Item_140866560* pTo)
    {
        Item_140866560* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_140866560& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140866560* pFirst, Item_140866560* pLast, Item_140866560* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140866560 InsertGap(Item_140866560* pWhere);
};

// 0x0000000140866560
Gap_140866560 Vector_140866560::InsertGap(Item_140866560* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140866560 tGap;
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
        Item_140866560* const pNew = static_cast<Item_140866560*>(sub_0000000140077310(reinterpret_cast<Array_140077310*>(this), nSize));
        Item_140866560* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140866560* const pAfter = pFirst + nCount;
        CopyTail(pWhere, pData + nOld, pAfter);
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
