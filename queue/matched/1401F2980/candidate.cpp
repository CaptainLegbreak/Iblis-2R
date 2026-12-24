struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001401F2980)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001401F2980 { void* pSlot0; AllocFn_00000001401F2980 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct PointerArray_00000001400F2350;
void sub_00000001400F2350(PointerArray_00000001400F2350* pThis, void** pDest);   // 0x00000001400F2350

struct Grow_00000001401F2980
{
    void** pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001401F2980
void sub_00000001401F2980(Grow_00000001401F2980* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_00000001401F2980 pfnAlloc = (*(AllocatorVtbl_00000001401F2980**)pAllocator)->pfnAlloc;
        void** pData = (void**)pfnAlloc(pAllocator, nNew * 0x8, 0x10);
        sub_00000001400F2350((PointerArray_00000001400F2350*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
