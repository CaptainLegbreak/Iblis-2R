struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014024FA50)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014024FA50 { void* pSlot0; AllocFn_000000014024FA50 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14024C860;
struct Element_14024C860;
void sub_000000014024C860(Array_14024C860* pThis, Element_14024C860* pDest);   // 0x000000014024C860

struct Grow_000000014024FA50
{
    Element_14024C860* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014024FA50
void sub_000000014024FA50(Grow_000000014024FA50* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014024FA50 pfnAlloc = (*(AllocatorVtbl_000000014024FA50**)pAllocator)->pfnAlloc;
        Element_14024C860* pData = (Element_14024C860*)pfnAlloc(pAllocator, nNew * 0xd4, 0x10);
        sub_000000014024C860((Array_14024C860*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
