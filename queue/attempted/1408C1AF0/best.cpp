// Opens a gap of nInsert pointer slots at pPos in a growable pointer array. Returns the gap as the slots that hold
// moved-from entries ([pFirst, pUninit)) and the slots past the old end ([pUninit, pLast)).
struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14088C930* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14088C930
{
    AllocatorFuncs_14088C930* pFuncs;
};
Allocator_14088C930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here

struct Gap_1408C1AF0
{
    void** pFirst;                              // 0x00
    void** pUninit;                             // 0x08
    void** pLast;                               // 0x10
};

struct Array_14051DA60
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1408C1AF0 InsertGap(void** pPos, unsigned long long nInsert);
};
void* sub_000000014051DA60(Array_14051DA60* pArray, unsigned long long nRequired);   // 0x000000014051DA60

// 0x00000001408C1AF0
Gap_1408C1AF0 Array_14051DA60::InsertGap(void** pPos, unsigned long long nInsert)
{
    Gap_1408C1AF0 tGap;
    unsigned long long nIndex = pPos - pData;
    unsigned long long nOld = nCount;
    unsigned long long nNew = nOld + nInsert;
    nCount = nNew;
    if (nNew <= nCapacity)
    {
        unsigned long long nGapEnd = nIndex + nInsert;
        void** pOldEnd = pData + nOld;
        if (nGapEnd < nOld)
        {
            void** pDest = pOldEnd;
            for (void** pSrc = pData + (nOld - nInsert); pSrc != pOldEnd; ++pSrc)
                *pDest++ = *pSrc;
            void** pTo = pData + nOld;
            for (void** pFrom = pData + (nOld - nInsert); pFrom != pPos;)
                *--pTo = *--pFrom;
            tGap.pFirst = pPos;
            tGap.pUninit = pPos + nInsert;
            tGap.pLast = pPos + nInsert;
        }
        else
        {
            void** pDest = pData + nGapEnd;
            for (void** pSrc = pPos; pSrc != pOldEnd; ++pSrc)
                *pDest++ = *pSrc;
            tGap.pFirst = pPos;
            tGap.pUninit = pData + nOld;
            tGap.pLast = pData + nGapEnd;
        }
        return tGap;
    }

    void** pNew = (void**)sub_000000014051DA60(this, nNew);
    void** pOut = pNew;
    for (void** pSrc = pData; pSrc != pPos; ++pSrc)
        *pOut++ = *pSrc;
    void** pAfter = pOut + nInsert;
    void** pDest = pAfter;
    for (void** pSrc = pPos; pSrc != pData + nOld; ++pSrc)
        *pDest++ = *pSrc;
    if (!bNotOwned)
    {
        void** pOld = pData;
        Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pFuncs->pfnFree(pAllocator, pOld);
    }
    pData = pNew;
    bNotOwned = 0;
    tGap.pFirst = pOut;
    tGap.pUninit = pOut;
    tGap.pLast = pAfter;
    return tGap;
}
