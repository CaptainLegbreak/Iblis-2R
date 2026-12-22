struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Where the opened gap is: pFirst..pLast is the gap, and pFirst..pInit the part of it that still holds old elements
// (to be assigned rather than constructed).
struct Gap_1402EC290
{
    int* pFirst;                            // 0x00
    int* pInit;                             // 0x08
    int* pLast;                             // 0x10
};

struct IntVector_1402EC290
{
    int* pData;                                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1402EC290 sub_00000001402EC290(int* pWhere, unsigned long long nCount);
};

template <class T>
__forceinline T* UninitializedCopy_1402EC290(T* pFirst, T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// blz::vector<int>: opens a gap of nCount elements at pWhere, moving the tail up (or into a new buffer grown by half
// again, at least to the new size), and says where the gap is.
// 0x00000001402EC290
Gap_1402EC290 IntVector_1402EC290::sub_00000001402EC290(int* pWhere, unsigned long long nCount)
{
    unsigned long long nIndex = pWhere - pData;
    unsigned long long nOld = nSize;
    unsigned long long nNew = nOld + nCount;
    nSize = nNew;
    Gap_1402EC290 tGap;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            int* pEnd = pData + nOld;
            UninitializedCopy_1402EC290(pData + (nOld - nCount), pEnd, pEnd);
            int* pBackDest = pData + nOld;
            for (int* pSrc = pData + (nOld - nCount); pSrc != pWhere; )
                *--pBackDest = *--pSrc;
            tGap.pFirst = pWhere;
            tGap.pInit = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            int* pEnd = pData + nOld;
            UninitializedCopy_1402EC290(pWhere, pEnd, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pInit = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
        return tGap;
    }
    unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
    if (nGrown < nNew)
        nGrown = nNew;
    nCapacity = nGrown;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    int* pNew = (int*)pfnAllocate(pAllocator, nGrown * sizeof(int), 16);
    int* pDest = UninitializedCopy_1402EC290(pData, pWhere, pNew);
    int* pGapEnd = pDest + nCount;
    UninitializedCopy_1402EC290(pWhere, pData + nOld, pGapEnd);
    if (!bNotOwned)
    {
        int* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pData = pNew;
    bNotOwned = 0;
    tGap.pFirst = pDest;
    tGap.pInit = pDest;
    tGap.pLast = pGapEnd;
    return tGap;
}
