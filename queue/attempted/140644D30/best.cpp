struct IAllocator_140644D30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140644D30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorRaw_140644D30;
typedef void* (*AllocFn_140644D30)(AllocatorRaw_140644D30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140644D30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140644D30 pfnAlloc;             // 0x08
};
struct AllocatorRaw_140644D30
{
    AllocatorVtbl_140644D30* pVtbl;         // 0x00
};

struct alignas(16) Element_140644D30
{
    unsigned long long a[6];                // 0x00
};

struct Range_140644D30
{
    Element_140644D30* pBegin;              // 0x00  first slot of the gap
    Element_140644D30* pMid;                // 0x08  end of the part that overlaps live elements
    Element_140644D30* pEnd;                // 0x10  end of the gap
};

struct Vector_140644D30
{
    Element_140644D30* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// Opens a gap of nCount elements before pWhere, growing the buffer by half when it is full, and reports the gap: where
// it starts, how much of it still holds moved-from elements, and where it ends.
// 0x0000000140644D30
Range_140644D30* sub_0000000140644D30(Vector_140644D30* pVector, Range_140644D30* pResult, Element_140644D30* pWhere, unsigned long long nCount)
{
    unsigned long long nOldSize = pVector->nSize;
    long long nIndex = pWhere - pVector->pData;
    unsigned long long nNewSize = nOldSize + nCount;
    pVector->nSize = nNewSize;
    if (nNewSize <= pVector->nCapacity)
    {
        Element_140644D30* pOldEnd = pVector->pData + nOldSize;
        if (nIndex + nCount < nOldSize)
        {
            Element_140644D30* pDst = pOldEnd;
            for (Element_140644D30* pSrc = pVector->pData + (nOldSize - nCount); pSrc != pOldEnd; ++pSrc, ++pDst)
                *pDst = *pSrc;
            Element_140644D30* pSrc = pVector->pData + (nOldSize - nCount);
            if (pSrc != pWhere)
            {
                Element_140644D30* pTo = pSrc + nCount;
                do
                {
                    --pSrc;
                    --pTo;
                    *pTo = *pSrc;
                } while (pSrc != pWhere);
            }
            pResult->pBegin = pWhere;
            pResult->pMid = pWhere + nCount;
            pResult->pEnd = pWhere + nCount;
        }
        else
        {
            Element_140644D30* pDst = pVector->pData + (nIndex + nCount);
            for (Element_140644D30* pSrc = pWhere; pSrc != pOldEnd; ++pSrc, ++pDst)
                *pDst = *pSrc;
            pResult->pBegin = pWhere;
            pResult->pMid = pVector->pData + nOldSize;
            pResult->pEnd = pVector->pData + (nIndex + nCount);
        }
    }
    else
    {
        unsigned long long nGrown = pVector->nCapacity + pVector->nCapacity / 2;
        if (nGrown >= nNewSize)
            nNewSize = nGrown;
        pVector->nCapacity = nNewSize;
        AllocatorRaw_140644D30* pAllocator = (AllocatorRaw_140644D30*)sub_0000000140BB4BD0();
        AllocFn_140644D30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Element_140644D30* pNew = (Element_140644D30*)pfnAlloc(pAllocator, nNewSize * sizeof(Element_140644D30), 16);
        Element_140644D30* pDst = pNew;
        for (Element_140644D30* pSrc = pVector->pData; pSrc != pWhere; ++pSrc, ++pDst)
            *pDst = *pSrc;
        Element_140644D30* pGapEnd = pDst + nCount;
        Element_140644D30* pOldEnd = pVector->pData + nOldSize;
        Element_140644D30* pTo = pGapEnd;
        for (Element_140644D30* pSrc = pWhere; pSrc != pOldEnd; ++pSrc, ++pTo)
            *pTo = *pSrc;
        if (!pVector->bNotOwned)
        {
            Element_140644D30* pOld = pVector->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pVector->pData = pNew;
        pVector->bNotOwned = 0;
        pResult->pBegin = pDst;
        pResult->pMid = pDst;
        pResult->pEnd = pGapEnd;
    }
    return pResult;
}
