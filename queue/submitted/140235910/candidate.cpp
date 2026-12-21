struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_0000000140235910
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_0000000140235910;
typedef void* (*AllocateFn_0000000140235910)(AllocatorObject_0000000140235910* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_0000000140235910
{
    void* pSlot0;
    AllocateFn_0000000140235910 pfnAllocate;   // 0x08
};
struct AllocatorObject_0000000140235910
{
    AllocatorTable_0000000140235910* pTable;
};

struct Element_0000000140235910
{
    char aData[0x1C0];
};

struct Array_0000000140235910
{
    Element_0000000140235910* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the array does not own
};

// Grows the array's storage to hold at least nCount elements (by half again, or to nCount if that is more), copies the
// elements over and frees the old block when the array owned it.
// 0x0000000140235910
void sub_0000000140235910(Array_0000000140235910* pThis, unsigned long long nCount)
{
    if (nCount <= pThis->nCapacity)
        return;
    unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nNew < nCount)
        nNew = nCount;
    pThis->nCapacity = nNew;
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_0000000140235910* pNew = (Element_0000000140235910*)pfnAllocate(pAllocator, nNew * sizeof(Element_0000000140235910), 16);
    Element_0000000140235910* pOut = pNew;
    Element_0000000140235910* pEnd = pThis->pData + pThis->nSize;
    for (Element_0000000140235910* pIn = pThis->pData; pIn != pEnd; ++pOut, ++pIn)
        *pOut = *pIn;
    if (!pThis->bFixed)
    {
        Element_0000000140235910* pOld = pThis->pData;
        ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->bFixed = 0;
    pThis->pData = pNew;
}
