struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014008DE20)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014008DE20 { void* pSlot0; AllocFn_000000014008DE20 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct PointerArray_000000014008DEC0;
void sub_000000014008DEC0(PointerArray_000000014008DEC0* pThis, void** pDest);   // 0x000000014008DEC0

struct Grow_000000014008DE20
{
    void** pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014008DE20
void sub_000000014008DE20(Grow_000000014008DE20* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014008DE20 pfnAlloc = (*(AllocatorVtbl_000000014008DE20**)pAllocator)->pfnAlloc;
        void** pData = (void**)pfnAlloc(pAllocator, nNew * 0x8, 0x10);
        sub_000000014008DEC0((PointerArray_000000014008DEC0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
