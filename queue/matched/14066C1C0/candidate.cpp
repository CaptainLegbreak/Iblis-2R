struct Registry_14066C7B0
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014066C1C0)(Registry_14066C7B0* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014066C1C0 { void* pSlot0; AllocFn_000000014066C1C0 pfnAlloc; };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_14066C1C0;

struct Grow_000000014066C1C0
{
    Element_14066C1C0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_000000014066C2F0(Grow_000000014066C1C0* pThis, Element_14066C1C0* pDest);   // 0x000000014066C2F0

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014066C1C0
void sub_000000014066C1C0(Grow_000000014066C1C0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
        AllocFn_000000014066C1C0 pfnAlloc = (*(AllocatorVtbl_000000014066C1C0**)pAllocator)->pfnAlloc;
        Element_14066C1C0* pData = (Element_14066C1C0*)pfnAlloc(pAllocator, nNew * 0x50, 8);
        sub_000000014066C2F0(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
