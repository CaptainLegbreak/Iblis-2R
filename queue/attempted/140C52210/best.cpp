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
struct Gap_140C52210
{
    void** pAssign;         // 0x00
    void** pConstruct;      // 0x08
    void** pEnd;            // 0x10
};

namespace
{
    __forceinline void** MoveForward_140C52210(void** pFirst, void** pLast, void** pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        return pDest;
    }

    __forceinline void** MoveBackward_140C52210(void** pFirst, void** pLast, void** pDestLast)
    {
        while (pLast != pFirst)
            *--pDestLast = *--pLast;
        return pDestLast;
    }
}

// The pointer array, with its one-entry insert.
struct Vector_140C52210 : Array_14088C930
{
    Gap_140C52210 sub_0000000140C52210(void** pPos);
};

// Opens a one-entry gap at pPos, growing the storage when it is full, and returns the ranges to fill.
// 0x0000000140C52210
Gap_140C52210 Vector_140C52210::sub_0000000140C52210(void** pPos)
{
    Array_14088C930* pArray = this;
    Gap_140C52210 result;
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
            MoveForward_140C52210(pEnd - nInsert, pEnd, pEnd);
            pEnd = pArray->pData + nOld;
            MoveBackward_140C52210(pPos, pEnd - nInsert, pEnd);
            result.pAssign = pPos;
            result.pConstruct = pPos + nInsert;
            result.pEnd = pPos + nInsert;
            return result;
        }
        MoveForward_140C52210(pPos, pArray->pData + nOld, pArray->pData + (nIndex + nInsert));
        result.pAssign = pPos;
        result.pConstruct = pArray->pData + nOld;
        result.pEnd = pArray->pData + (nIndex + nInsert);
        return result;
    }
    void** pNew = (void**)sub_000000014088C930(pArray, nNew);
    void** pGap = MoveForward_140C52210(pArray->pData, pPos, pNew);
    void** pAfter = pGap + nInsert;
    MoveForward_140C52210(pPos, pArray->pData + nOld, pAfter);
    if (!pArray->bNotOwned)
    {
        void** pOld = pArray->pData;
        Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pFuncs->pfnFree(pAllocator, pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
    result.pAssign = pGap;
    result.pConstruct = pGap;
    result.pEnd = pAfter;
    return result;
}
