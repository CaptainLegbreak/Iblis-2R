struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001402BF4A0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001402BF4A0 { void* pSlot0; AllocFn_00000001402BF4A0 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1402BE3E0;
struct Element_1402BE3E0;
void sub_00000001402BE3E0(Array_1402BE3E0* pThis, Element_1402BE3E0* pDest);   // 0x00000001402BE3E0

struct Grow_00000001402BF4A0
{
    Element_1402BE3E0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001402BF4A0
void sub_00000001402BF4A0(Grow_00000001402BF4A0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_00000001402BF4A0 pfnAlloc = (*(AllocatorVtbl_00000001402BF4A0**)pAllocator)->pfnAlloc;
        Element_1402BE3E0* pData = (Element_1402BE3E0*)pfnAlloc(pAllocator, nNew * 0x1fc, 0x10);
        sub_00000001402BE3E0((Array_1402BE3E0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
