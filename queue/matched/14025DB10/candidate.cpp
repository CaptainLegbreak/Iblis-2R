struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014025DB10)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014025DB10 { void* pSlot0; AllocFn_000000014025DB10 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_14025C930;
struct Element_14025C930;
void sub_000000014025C930(Array_14025C930* pThis, Element_14025C930* pDest);   // 0x000000014025C930

struct Grow_000000014025DB10
{
    Element_14025C930* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014025DB10
void sub_000000014025DB10(Grow_000000014025DB10* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014025DB10 pfnAlloc = (*(AllocatorVtbl_000000014025DB10**)pAllocator)->pfnAlloc;
        Element_14025C930* pData = (Element_14025C930*)pfnAlloc(pAllocator, nNew * 0x1ac, 0x10);
        sub_000000014025C930((Array_14025C930*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
