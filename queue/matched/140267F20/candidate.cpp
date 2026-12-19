struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140267F20)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140267F20 { void* pSlot0; AllocFn_0000000140267F20 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct WideBuffer_140267EB0;
void sub_0000000140267EB0(WideBuffer_140267EB0* pThis, unsigned short* pDest);   // 0x0000000140267EB0

struct Grow_0000000140267F20
{
    unsigned short* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140267F20
void sub_0000000140267F20(Grow_0000000140267F20* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_0000000140267F20 pfnAlloc = (*(AllocatorVtbl_0000000140267F20**)pAllocator)->pfnAlloc;
        unsigned short* pData = (unsigned short*)pfnAlloc(pAllocator, nNew * 2, 0x10);
        sub_0000000140267EB0((WideBuffer_140267EB0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
