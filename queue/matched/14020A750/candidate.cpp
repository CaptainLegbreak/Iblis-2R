struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014020A750)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014020A750 { void* pSlot0; AllocFn_000000014020A750 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1402077C0;
struct Element_1402077C0;
void sub_00000001402077C0(Array_1402077C0* pThis, Element_1402077C0* pDest);   // 0x00000001402077C0

struct Grow_000000014020A750
{
    Element_1402077C0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014020A750
void sub_000000014020A750(Grow_000000014020A750* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014020A750 pfnAlloc = (*(AllocatorVtbl_000000014020A750**)pAllocator)->pfnAlloc;
        Element_1402077C0* pData = (Element_1402077C0*)pfnAlloc(pAllocator, nNew * 0x2ec, 0x10);
        sub_00000001402077C0((Array_1402077C0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
