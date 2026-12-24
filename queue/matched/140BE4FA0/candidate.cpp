// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void* aData[5];                         // 0x00
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Object_140481200
{
    char data[1];
};
void sub_0000000140B8A8E0(Object_140481200* pThis, Object_140481200* pOther);   // 0x0000000140B8A8E0
// iblis: differs the assignment of the block at +0x30; its result is not used here
struct Item_140BE4FA0
{
    String_14007A040 tName;                 // 0x000
    unsigned long long nValue;              // 0x028
    char aBlock[0x100];                     // 0x030
    unsigned long long nTrailer;            // 0x150

    __forceinline void MoveFrom(Item_140BE4FA0& tOther)
    {
        tName.MoveFrom(tOther.tName);
        nValue = tOther.nValue;
        sub_0000000140B8A8E0(reinterpret_cast<Object_140481200*>(aBlock), reinterpret_cast<Object_140481200*>(tOther.aBlock));
        nTrailer = tOther.nTrailer;
    }
};
struct Element_0000000140BE4F20;
Element_0000000140BE4F20* sub_0000000140BE4F20(const Element_0000000140BE4F20* pFirst, const Element_0000000140BE4F20* pLast, Element_0000000140BE4F20* pDest);   // 0x0000000140BE4F20
struct Elem_14063F420;
void sub_000000014063F420(Elem_14063F420* pFirst, Elem_14063F420* pLast);   // 0x000000014063F420
struct Array_140BE4C10;
void* sub_0000000140BE4C10(Array_140BE4C10* pArray, unsigned long long nMinCapacity);   // 0x0000000140BE4C10

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140BE4FA0
{
    Item_140BE4FA0* pFirst;                 // 0x00
    Item_140BE4FA0* pAssign;                // 0x08
    Item_140BE4FA0* pLast;                  // 0x10
};
struct Vector_140BE4FA0
{
    Item_140BE4FA0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140BE4FA0* CopyRange(Item_140BE4FA0* p, Item_140BE4FA0* pEnd, Item_140BE4FA0* pTo)
    {
        return reinterpret_cast<Item_140BE4FA0*>(sub_0000000140BE4F20(reinterpret_cast<Element_0000000140BE4F20*>(p), reinterpret_cast<Element_0000000140BE4F20*>(pEnd), reinterpret_cast<Element_0000000140BE4F20*>(pTo)));
    }
    static __forceinline void MoveBackward(Item_140BE4FA0* pFirst, Item_140BE4FA0* pLast, Item_140BE4FA0* pTo)
    {
        while (pLast != pFirst)
        {
            --pLast;
            --pTo;
            pTo->MoveFrom(*pLast);
        }
    }
    Gap_140BE4FA0 InsertGap(Item_140BE4FA0* pWhere, unsigned long long nCount);
};

// 0x0000000140BE4FA0
Gap_140BE4FA0 Vector_140BE4FA0::InsertGap(Item_140BE4FA0* pWhere, unsigned long long nCount)
{
    Gap_140BE4FA0 tGap;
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
        Item_140BE4FA0* const pNew = static_cast<Item_140BE4FA0*>(sub_0000000140BE4C10(reinterpret_cast<Array_140BE4C10*>(this), nSize));
        Item_140BE4FA0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140BE4FA0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_000000014063F420(reinterpret_cast<Elem_14063F420*>(pData), reinterpret_cast<Elem_14063F420*>(pData + nOld));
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
