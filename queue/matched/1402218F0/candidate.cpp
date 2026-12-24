struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001402218F0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001402218F0 { void* pSlot0; AllocFn_00000001402218F0 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_14021FC30;
struct Element_14021FC30;
void sub_000000014021FC30(Array_14021FC30* pThis, Element_14021FC30* pDest);   // 0x000000014021FC30

struct Grow_00000001402218F0
{
    Element_14021FC30* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001402218F0
void sub_00000001402218F0(Grow_00000001402218F0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_00000001402218F0 pfnAlloc = (*(AllocatorVtbl_00000001402218F0**)pAllocator)->pfnAlloc;
        Element_14021FC30* pData = (Element_14021FC30*)pfnAlloc(pAllocator, nNew * 0x160, 0x10);
        sub_000000014021FC30((Array_14021FC30*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
