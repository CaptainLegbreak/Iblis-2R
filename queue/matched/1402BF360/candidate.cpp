struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001402BF360)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001402BF360 { void* pSlot0; AllocFn_00000001402BF360 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1402BDF10;
struct Element_1402BDF10;
void sub_00000001402BDF10(Array_1402BDF10* pThis, Element_1402BDF10* pDest);   // 0x00000001402BDF10

struct Grow_00000001402BF360
{
    Element_1402BDF10* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001402BF360
void sub_00000001402BF360(Grow_00000001402BF360* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_00000001402BF360 pfnAlloc = (*(AllocatorVtbl_00000001402BF360**)pAllocator)->pfnAlloc;
        Element_1402BDF10* pData = (Element_1402BDF10*)pfnAlloc(pAllocator, nNew * 0x128, 0x10);
        sub_00000001402BDF10((Array_1402BDF10*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
