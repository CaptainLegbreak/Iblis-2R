#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_1409992C0
{
    void* p00;                              // 0x00
    unsigned short n08;                     // 0x08

    __forceinline Item_1409992C0& operator=(const Item_1409992C0& t)
    {
        p00 = t.p00;
        n08 = t.n08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409992C0
{
    Item_1409992C0* pFirst;                 // 0x00
    Item_1409992C0* pAssign;                // 0x08
    Item_1409992C0* pLast;                  // 0x10
};

struct GrowArray_1409994F0
{
    void* pData;                                   // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};
void* sub_00000001409994F0(GrowArray_1409994F0* pThis, unsigned long long nRequired);   // 0x00000001409994F0

struct Vector_1409992C0
{
    Item_1409992C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1409992C0* CopyRange(Item_1409992C0* p, Item_1409992C0* pEnd, Item_1409992C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_1409992C0* CopyTail(Item_1409992C0* const& pIn, Item_1409992C0* pEnd, Item_1409992C0* pTo)
    {
        Item_1409992C0* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_1409992C0& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1409992C0* pFirst, Item_1409992C0* pLast, Item_1409992C0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1409992C0 InsertGap(Item_1409992C0* pWhere);   // 0x00000001409992C0

    struct Result
    {
        Item_1409992C0* pItem;
        bool bInserted;
    };
    Result sub_0000000140999120(Item_1409992C0* pHint, const unsigned long long& nKey);
};


// Adds a key with a zero value to the sorted array unless it is there; says where it is and whether it was added.
// 0x0000000140999120
Vector_1409992C0::Result Vector_1409992C0::sub_0000000140999120(Item_1409992C0* pHint, const unsigned long long& nKey)
{
    Item_1409992C0* pBegin = pData;
    Item_1409992C0* pEnd = pBegin + nSize;
    Item_1409992C0 tNew;
    tNew.p00 = (void*)nKey;
    tNew.n08 = 0;
    Item_1409992C0* pFirst = pBegin;
    Item_1409992C0* pLast = pEnd;
    while (pFirst != pLast)
    {
        Item_1409992C0* pMid = pFirst + (pLast - pFirst) / 2;
        if ((unsigned long long)pMid->p00 < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    const long long nIndex = pFirst - pBegin;
    if (pFirst == pEnd)
    {
        unsigned long long nOld = nCapacity;
        if (nSize == nOld && nOld + 1 > nOld)
        {
            Item_1409992C0* pNew = (Item_1409992C0*)sub_00000001409994F0((GrowArray_1409994F0*)this, nOld + 1);
            CopyRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
                sub_0000000140BB4BD0()->Free(pData);
            pData = pNew;
            bNotOwned = 0;
        }
        new (&pData[nSize]) Item_1409992C0(tNew);
        ++nSize;
    }
    else
    {
        if (!(nKey < (unsigned long long)pFirst->p00))
        {
            Result tFound = { pFirst, false };
            return tFound;
        }
        Gap_1409992C0 tGap = InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Item_1409992C0(tNew);
        else
            *tGap.pFirst = tNew;
    }
    Result tAdded = { pData + nIndex, true };
    return tAdded;
}
