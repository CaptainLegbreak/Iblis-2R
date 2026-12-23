struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140D1B220)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140D1B220 { void* pSlot0; AllocFn_0000000140D1B220 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_0000000140CB9220;

struct Array_140D1B5C0
{
    Element_0000000140CB9220* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_0000000140D1B5C0(Array_140D1B5C0*a,Element_0000000140CB9220*out);   // 0x0000000140D1B5C0

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140D1B220
void sub_0000000140D1B220(Array_140D1B5C0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_0000000140D1B220 pfnAlloc = (*(AllocatorVtbl_0000000140D1B220**)pAllocator)->pfnAlloc;
        Element_0000000140CB9220* pData = (Element_0000000140CB9220*)pfnAlloc(pAllocator, nNew * 0x1e8, 0x10);
        sub_0000000140D1B5C0(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
