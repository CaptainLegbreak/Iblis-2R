struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocateFn_140853D40)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140853D40 { void* pSlot0; AllocateFn_140853D40 pfnAllocate; };

// Storage for a callable: the inline buffer when it fits and may be used, else heap memory whose address is left in
// the buffer's first word, tagged with bit 0.
// 0x0000000140853D40
void* sub_0000000140853D40(unsigned long long* pInline, unsigned long long nSize, unsigned long long nAlignment,
                           bool bMayUseInline)
{
    if (bMayUseInline && nSize <= 0x108 && nAlignment <= 8)
        return pInline;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocateFn_140853D40 pfnAllocate = (*(AllocatorVtbl_140853D40**)pAllocator)->pfnAllocate;
    void* pMemory = pfnAllocate(pAllocator, nSize, 0x10);
    if (pMemory != pInline)
        *pInline = (unsigned long long)pMemory | 1;
    return pMemory;
}
