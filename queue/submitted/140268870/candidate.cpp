struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140268870)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140268870 { void* pSlot0; AllocFn_0000000140268870 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1402671D0;
struct Element_1402671D0;
void sub_00000001402671D0(Array_1402671D0* pThis, Element_1402671D0* pDest);   // 0x00000001402671D0

struct Grow_0000000140268870
{
    Element_1402671D0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140268870
void sub_0000000140268870(Grow_0000000140268870* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_0000000140268870 pfnAlloc = (*(AllocatorVtbl_0000000140268870**)pAllocator)->pfnAlloc;
        Element_1402671D0* pData = (Element_1402671D0*)pfnAlloc(pAllocator, nNew * 0x144, 0x10);
        sub_00000001402671D0((Array_1402671D0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
