struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014091F720)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014091F720 { void* pSlot0; AllocFn_000000014091F720 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_14091F720;

struct Grow_000000014091F720
{
    Element_14091F720* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_000000014091FBF0(Grow_000000014091F720* pThis, Element_14091F720* pDest);   // 0x000000014091FBF0

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014091F720
void sub_000000014091F720(Grow_000000014091F720* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014091F720 pfnAlloc = (*(AllocatorVtbl_000000014091F720**)pAllocator)->pfnAlloc;
        Element_14091F720* pData = (Element_14091F720*)pfnAlloc(pAllocator, nNew * 0x40, 0x10);
        sub_000000014091FBF0(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
