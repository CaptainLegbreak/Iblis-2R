struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140267E10)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140267E10 { void* pSlot0; AllocFn_0000000140267E10 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140267D80;
struct Element_140267D80;
void sub_0000000140267D80(Array_140267D80* pThis, Element_140267D80* pDest);   // 0x0000000140267D80

struct Grow_0000000140267E10
{
    Element_140267D80* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140267E10
void sub_0000000140267E10(Grow_0000000140267E10* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_0000000140267E10 pfnAlloc = (*(AllocatorVtbl_0000000140267E10**)pAllocator)->pfnAlloc;
        Element_140267D80* pData = (Element_140267D80*)pfnAlloc(pAllocator, nNew * 0x48, 0x10);
        sub_0000000140267D80((Array_140267D80*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
