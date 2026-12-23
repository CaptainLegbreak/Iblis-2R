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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    void* aData[5];                         // 0x00
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Object_14008B440
{
    char data[1];
};
void sub_0000000140C04FA0(Object_14008B440* pThis, Object_14008B440* pOther);   // 0x0000000140C04FA0
// iblis: differs the assignment of the block at +0x30; its result is not used here
struct Item_140C603B0
{
    String_140088E90 tName;                 // 0x000
    unsigned long long nValue;              // 0x028
    char aBlock[0x120];                     // 0x030
    unsigned long long nTrailer;            // 0x150

    __forceinline void MoveFrom(Item_140C603B0& tOther)
    {
        tName.MoveFrom(tOther.tName);
        nValue = tOther.nValue;
        sub_0000000140C04FA0(reinterpret_cast<Object_14008B440*>(aBlock), reinterpret_cast<Object_14008B440*>(tOther.aBlock));
        nTrailer = tOther.nTrailer;
    }
};
struct Element_0000000140C60330;
Element_0000000140C60330* sub_0000000140C60330(const Element_0000000140C60330* pFirst, const Element_0000000140C60330* pLast, Element_0000000140C60330* pDest);   // 0x0000000140C60330
struct Elem_1406AEC20;
void sub_00000001406AEC20(Elem_1406AEC20* pFirst, Elem_1406AEC20* pLast);   // 0x00000001406AEC20
struct Array_140C60020;
void* sub_0000000140C60020(Array_140C60020* pArray, unsigned long long nMinCapacity);   // 0x0000000140C60020

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C603B0
{
    Item_140C603B0* pFirst;                 // 0x00
    Item_140C603B0* pAssign;                // 0x08
    Item_140C603B0* pLast;                  // 0x10
};
struct Vector_140C603B0
{
    Item_140C603B0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140C603B0* CopyRange(Item_140C603B0* p, Item_140C603B0* pEnd, Item_140C603B0* pTo)
    {
        return reinterpret_cast<Item_140C603B0*>(sub_0000000140C60330(reinterpret_cast<Element_0000000140C60330*>(p), reinterpret_cast<Element_0000000140C60330*>(pEnd), reinterpret_cast<Element_0000000140C60330*>(pTo)));
    }
    static __forceinline void MoveBackward(Item_140C603B0* pFirst, Item_140C603B0* pLast, Item_140C603B0* pTo)
    {
        while (pLast != pFirst)
        {
            --pLast;
            --pTo;
            pTo->MoveFrom(*pLast);
        }
    }
    Gap_140C603B0 InsertGap(Item_140C603B0* pWhere, unsigned long long nCount);
};

// 0x0000000140C603B0
Gap_140C603B0 Vector_140C603B0::InsertGap(Item_140C603B0* pWhere, unsigned long long nCount)
{
    Gap_140C603B0 tGap;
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
        Item_140C603B0* const pNew = static_cast<Item_140C603B0*>(sub_0000000140C60020(reinterpret_cast<Array_140C60020*>(this), nSize));
        Item_140C603B0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140C603B0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001406AEC20(reinterpret_cast<Elem_1406AEC20*>(pData), reinterpret_cast<Elem_1406AEC20*>(pData + nOld));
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
