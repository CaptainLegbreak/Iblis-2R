struct AllocatorObject_1408DC8A0;
struct AllocatorVtbl_1408DC8A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1408DC8A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorObject_1408DC8A0
{
    AllocatorVtbl_1408DC8A0* pVtbl;
};
AllocatorObject_1408DC8A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Capacity_1408DC8A0
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};
extern Capacity_1408DC8A0 g_0000000141E4EB50;   // 0x0000000141E4EB50

// 0x00000001408DC8A0
void* sub_00000001408DC8A0(void* pUnused, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (g_0000000141E4EB50.nCapacity >> 1) + g_0000000141E4EB50.nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    g_0000000141E4EB50.nCapacity = nCapacity;
    AllocatorObject_1408DC8A0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1408DC8A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * 16, 16);
}
