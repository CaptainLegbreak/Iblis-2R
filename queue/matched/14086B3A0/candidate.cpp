struct IAllocator_415AEB00;
struct AllocatorVtbl_14086B3A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_14086B3A0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Capacity_14086B3A0
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};
extern long long g_0000000141D5F8A0;   // 0x0000000141D5F8A0

// 0x000000014086B3A0
void* sub_000000014086B3A0(void* pUnused, unsigned long long nMinimum)
{
    Capacity_14086B3A0* pCap = (Capacity_14086B3A0*)&g_0000000141D5F8A0;
    unsigned long long nCapacity = (pCap->nCapacity >> 1) + pCap->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pCap->nCapacity = nCapacity;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * 16, 16);
}
