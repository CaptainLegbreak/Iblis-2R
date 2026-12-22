// Opens a gap for some elements at a place in the array, growing the storage when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_140105660
{
    unsigned char n00;                      // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140105660
{
    Item_140105660* pFirst;                 // 0x00
    Item_140105660* pAssign;                // 0x08
    Item_140105660* pLast;                  // 0x10
};

struct Array_1401048D0;
void* sub_00000001401048D0(Array_1401048D0* pThis, unsigned long long nRequired);   // 0x00000001401048D0

struct Vector_140105660
{
    Item_140105660* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140105660* CopyRange(Item_140105660* p, Item_140105660* pEnd, Item_140105660* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140105660* pFirst, Item_140105660* pLast, Item_140105660* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140105660 InsertGap(Item_140105660* pWhere, unsigned long long nCount);
};

// 0x0000000140105660
Gap_140105660 Vector_140105660::InsertGap(Item_140105660* pWhere, unsigned long long nCount)
{
    Gap_140105660 tGap;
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
        Item_140105660* const pNew = static_cast<Item_140105660*>(sub_00000001401048D0(reinterpret_cast<Array_1401048D0*>(this), nSize));
        Item_140105660* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140105660* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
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
