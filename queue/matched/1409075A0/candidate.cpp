// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1409075A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Array_0000000140907C40;
void* sub_0000000140907C40(Array_0000000140907C40* pArray, unsigned long long nRequired);   // 0x0000000140907C40

// What an element holds after its first eight bytes.
struct Body_1409075A0
{
    void* a[0x25];

    Body_1409075A0(Body_1409075A0&& tOther);   // 0x0000000140908B00
    ~Body_1409075A0();   // 0x00000001408F69D0
};
struct Item_1409075A0
{
    void* p00;                              // 0x00
    Body_1409075A0 t08;                            // 0x08

    Item_1409075A0(Item_1409075A0&& tOther) : p00(tOther.p00), t08(static_cast<Body_1409075A0&&>(tOther.t08)) {}
    void MoveFrom(Item_1409075A0& tOther);   // 0x0000000140907410
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409075A0
{
    Item_1409075A0* pFirst;                           // 0x00
    Item_1409075A0* pAssign;                          // 0x08
    Item_1409075A0* pLast;                            // 0x10
};

struct Vector_1409075A0
{
    Item_1409075A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void DestroyRange(Item_1409075A0* p, Item_1409075A0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1409075A0();
    }
    static __forceinline Item_1409075A0* CopyRange(Item_1409075A0* p, Item_1409075A0* pEnd, Item_1409075A0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1409075A0(static_cast<Item_1409075A0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1409075A0* pFirst, Item_1409075A0* pLast, Item_1409075A0* pTo)
    {
        while (pLast != pFirst)
            (--pTo)->MoveFrom(*--pLast);
    }
    Gap_1409075A0 InsertGap(Item_1409075A0* pWhere, unsigned long long nWanted);
};

// 0x00000001409075A0
Gap_1409075A0 Vector_1409075A0::InsertGap(Item_1409075A0* pWhere, unsigned long long nWanted)
{ Item_1409075A0*& l_pWhere = pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1409075A0 tGap;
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
        Item_1409075A0* const pNew = static_cast<Item_1409075A0*>(sub_0000000140907C40(reinterpret_cast<Array_0000000140907C40*>(this), nNew));
        Item_1409075A0* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_1409075A0* const pAfter = pFirst + nCount;
        CopyRange(l_pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            if (pMemory)
                reinterpret_cast<IMemory_1409075A0*>(&g_0000000141C1DCD0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
