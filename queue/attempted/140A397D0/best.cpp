// Opens room for nCount pointers before pWhere in a growable pointer array (capacity's top bit: storage not owned).
// Returns {first, last, end}: [first, last) are moved-from slots to assign, [last, end) are raw slots to construct.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* Item_0000000140A397D0;

struct Range_0000000140A397D0
{
    Item_0000000140A397D0* pFirst;      // 0x00
    Item_0000000140A397D0* pLast;       // 0x08
    Item_0000000140A397D0* pEnd;        // 0x10
};

static inline Item_0000000140A397D0* MoveForward_0000000140A397D0(Item_0000000140A397D0* pFirst,
                                                                   Item_0000000140A397D0* pLast,
                                                                   Item_0000000140A397D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

static inline void MoveBackward_0000000140A397D0(Item_0000000140A397D0* pFirst, Item_0000000140A397D0* pLast,
                                                  Item_0000000140A397D0* pDestEnd)
{
    while (pLast != pFirst)
        *--pDestEnd = *--pLast;
}

struct Array_0000000140A397D0
{
    Item_0000000140A397D0* pData;       // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10  top bit: storage not owned

    Range_0000000140A397D0 sub_0000000140A397D0(Item_0000000140A397D0* pWhere, unsigned long long nCount);
};

// 0x0000000140A397D0
Range_0000000140A397D0 Array_0000000140A397D0::sub_0000000140A397D0(Item_0000000140A397D0* pWhere, unsigned long long nCount)
{
    Range_0000000140A397D0 tRange;
    unsigned long long nIndex = pWhere - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nNewSize = nOldSize + nCount;
    nSize = nNewSize;
    if (nNewSize <= (nCapacity & 0x7FFFFFFFFFFFFFFFull))
    {
        if (nIndex + nCount < nOldSize)
        {
            Item_0000000140A397D0* pOldEnd = pData + nOldSize;
            MoveForward_0000000140A397D0(pData + (nOldSize - nCount), pOldEnd, pOldEnd);
            MoveBackward_0000000140A397D0(pWhere, pData + (nOldSize - nCount), pData + nOldSize);
            tRange.pFirst = pWhere;
            tRange.pLast = pWhere + nCount;
            tRange.pEnd = pWhere + nCount;
        }
        else
        {
            MoveForward_0000000140A397D0(pWhere, pData + nOldSize, pData + nIndex + nCount);
            tRange.pFirst = pWhere;
            tRange.pLast = pData + nOldSize;
            tRange.pEnd = pData + nIndex + nCount;
        }
        return tRange;
    }

    unsigned long long nCapacityNow = nCapacity & 0x7FFFFFFFFFFFFFFFull;
    unsigned long long nGrow = nCapacityNow + (nCapacityNow >> 1);
    if (nGrow >= nNewSize)
        nNewSize = nGrow;
    nCapacity = (nCapacity & 0x8000000000000000ull) | (nNewSize & 0x7FFFFFFFFFFFFFFFull);
    Item_0000000140A397D0* pNew =
        (Item_0000000140A397D0*)sub_0000000140BB4BD0()->Allocate(nNewSize * sizeof(Item_0000000140A397D0), 16);
    Item_0000000140A397D0* pGap = MoveForward_0000000140A397D0(pData, pWhere, pNew);
    Item_0000000140A397D0* pAfter = pGap + nCount;
    MoveForward_0000000140A397D0(pWhere, pData + nOldSize, pAfter);
    if ((long long)nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(pData);
    pData = pNew;
    nCapacity &= 0x7FFFFFFFFFFFFFFFull;
    tRange.pFirst = pGap;
    tRange.pLast = pGap;
    tRange.pEnd = pAfter;
    return tRange;
}
