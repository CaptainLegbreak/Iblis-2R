struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140C98550)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140C98550 { void* pSlot0; AllocFn_0000000140C98550 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Element_0000000140C3DFE0;

struct Array_140C988F0
{
    Element_0000000140C3DFE0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_0000000140C988F0(Array_140C988F0*a,Element_0000000140C3DFE0*out);   // 0x0000000140C988F0

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140C98550
void sub_0000000140C98550(Array_140C988F0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140C98550 pfnAlloc = (*(AllocatorVtbl_0000000140C98550**)pAllocator)->pfnAlloc;
        Element_0000000140C3DFE0* pData = (Element_0000000140C3DFE0*)pfnAlloc(pAllocator, nNew * 0x1e8, 0x10);
        sub_0000000140C988F0(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
