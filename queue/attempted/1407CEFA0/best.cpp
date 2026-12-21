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

struct Array_14088C930
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_000000014088C930(Array_14088C930* pArray, unsigned long long nMinCapacity);   // 0x000000014088C930

// The ranges an insert leaves for its caller: [pAssign, pConstruct) holds old entries to overwrite,
// [pConstruct, pEnd) is raw storage to construct in.
struct Gap_1407CEFA0
{
    void** pAssign;         // 0x00
    void** pConstruct;      // 0x08
    void** pEnd;            // 0x10
};

namespace
{
    __forceinline void** MoveForward_1407CEFA0(void** pFirst, void** pLast, void** pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        return pDest;
    }

    __forceinline void** MoveBackward_1407CEFA0(void** pFirst, void** pLast, void** pDestLast)
    {
        while (pLast != pFirst)
            *--pDestLast = *--pLast;
        return pDestLast;
    }
}

// Opens a one-entry gap at pPos, growing the storage when it is full, and returns the ranges to fill.
// 0x00000001407CEFA0
Gap_1407CEFA0* sub_00000001407CEFA0(Array_14088C930* pArray, Gap_1407CEFA0* pResult, void** pPos)
{
    const unsigned long long nInsert = 1;
    unsigned long long nOld = pArray->nCount;
    unsigned long long nIndex = pPos - pArray->pData;
    unsigned long long nNew = nOld + nInsert;
    pArray->nCount = nNew;
    if (nNew <= pArray->nCapacity)
    {
        if (nIndex + nInsert < nOld)
        {
            void** pEnd = pArray->pData + nOld;
            MoveForward_1407CEFA0(pEnd - nInsert, pEnd, pEnd);
            pEnd = pArray->pData + nOld;
            MoveBackward_1407CEFA0(pPos, pEnd - nInsert, pEnd);
            pResult->pAssign = pPos;
            pResult->pConstruct = pPos + nInsert;
            pResult->pEnd = pPos + nInsert;
            return pResult;
        }
        MoveForward_1407CEFA0(pPos, pArray->pData + nOld, pArray->pData + (nIndex + nInsert));
        pResult->pAssign = pPos;
        pResult->pConstruct = pArray->pData + nOld;
        pResult->pEnd = pArray->pData + (nIndex + nInsert);
        return pResult;
    }
    void** pNew = (void**)sub_000000014088C930(pArray, nNew);
    void** pGap = MoveForward_1407CEFA0(pArray->pData, pPos, pNew);
    void** pAfter = pGap + nInsert;
    MoveForward_1407CEFA0(pPos, pArray->pData + nOld, pAfter);
    if (!pArray->bNotOwned)
    {
        void** pOld = pArray->pData;
        Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pFuncs->pfnFree(pAllocator, pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
    pResult->pAssign = pGap;
    pResult->pConstruct = pGap;
    pResult->pEnd = pAfter;
    return pResult;
}
