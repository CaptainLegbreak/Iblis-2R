// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1400E3DF0
{
    unsigned long long a[2];
};

// The slots opened by InsertGap: [pFirst, pAssignEnd) hold moved-from elements to assign over,
// [pAssignEnd, pLast) are raw memory to construct in.
struct Gap_1400E3DF0
{
    Element_1400E3DF0* pFirst;
    Element_1400E3DF0* pAssignEnd;
    Element_1400E3DF0* pLast;

    Gap_1400E3DF0(Element_1400E3DF0* p0, Element_1400E3DF0* p1, Element_1400E3DF0* p2) : pFirst(p0), pAssignEnd(p1), pLast(p2) {}
};

static __forceinline Element_1400E3DF0* UninitializedMove_1400E3DF0(Element_1400E3DF0* pFirst, Element_1400E3DF0* pLast, Element_1400E3DF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

static __forceinline void MoveBackward_1400E3DF0(Element_1400E3DF0* pFirst, Element_1400E3DF0* pLast, Element_1400E3DF0* pDestLast)
{
    while (pLast != pFirst)
        *--pDestLast = *--pLast;
}

struct Vector_1400E3DF0
{
    Element_1400E3DF0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1400E3DF0 InsertGap(Element_1400E3DF0* pPos);
};

// Opens room for one element at pPos (growing by half when full) and says which slots the caller fills.
// 0x00000001400E3DF0
Gap_1400E3DF0 Vector_1400E3DF0::InsertGap(Element_1400E3DF0* pPos)
{
    unsigned long long nOldSize = nSize;
    unsigned long long nNewSize = nOldSize + 1;
    long long nIndex = pPos - pData;
    nSize = nNewSize;
    if (nNewSize <= nCapacity)
    {
        Element_1400E3DF0* pEnd = pData + nOldSize;
        if ((unsigned long long)(nIndex + 1) < nOldSize)
        {
            UninitializedMove_1400E3DF0(pEnd - 1, pEnd, pEnd);
            MoveBackward_1400E3DF0(pPos, pData + nOldSize - 1, pData + nOldSize);
            return Gap_1400E3DF0(pPos, pPos + 1, pPos + 1);
        }
        UninitializedMove_1400E3DF0(pPos, pEnd, pData + nIndex + 1);
        return Gap_1400E3DF0(pPos, pData + nOldSize, pData + nIndex + 1);
    }

    unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
    if (nNewCapacity < nNewSize)
        nNewCapacity = nNewSize;
    nCapacity = nNewCapacity;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    Element_1400E3DF0* pNew = (Element_1400E3DF0*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1400E3DF0), 0x10);
    Element_1400E3DF0* pGap = UninitializedMove_1400E3DF0(pData, pPos, pNew);
    Element_1400E3DF0* pAfter = pGap + 1;
    UninitializedMove_1400E3DF0(pPos, pData + nOldSize, pAfter);
    if (!bNotOwned)
    {
        Element_1400E3DF0* pOld = pData;
        IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
        pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, pOld);
    }
    pData = pNew;
    bNotOwned = 0;
    return Gap_1400E3DF0(pGap, pGap, pAfter);
}
