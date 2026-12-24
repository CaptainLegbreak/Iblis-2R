struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140221850)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140221850 { void* pSlot0; AllocFn_0000000140221850 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_14021F970;
struct Element_14021F970;
void sub_000000014021F970(Array_14021F970* pThis, Element_14021F970* pDest);   // 0x000000014021F970

struct Grow_0000000140221850
{
    Element_14021F970* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140221850
void sub_0000000140221850(Grow_0000000140221850* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140221850 pfnAlloc = (*(AllocatorVtbl_0000000140221850**)pAllocator)->pfnAlloc;
        Element_14021F970* pData = (Element_14021F970*)pfnAlloc(pAllocator, nNew * 0x1cc, 0x10);
        sub_000000014021F970((Array_14021F970*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
