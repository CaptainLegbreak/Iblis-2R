struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001402BF120)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001402BF120 { void* pSlot0; AllocFn_00000001402BF120 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1402BD930;
struct Element_1402BD930;
void sub_00000001402BD930(Array_1402BD930* pThis, Element_1402BD930* pDest);   // 0x00000001402BD930

struct Grow_00000001402BF120
{
    Element_1402BD930* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001402BF120
void sub_00000001402BF120(Grow_00000001402BF120* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_00000001402BF120 pfnAlloc = (*(AllocatorVtbl_00000001402BF120**)pAllocator)->pfnAlloc;
        Element_1402BD930* pData = (Element_1402BD930*)pfnAlloc(pAllocator, nNew * 0x138, 0x10);
        sub_00000001402BD930((Array_1402BD930*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
