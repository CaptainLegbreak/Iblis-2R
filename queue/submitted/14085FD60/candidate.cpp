struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void (*Slot0)(IAllocator_415AEB00*);
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x000000014085FD60
void* sub_000000014085FD60(void* a, void* b, unsigned long long nAlign, unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nSize, nAlign);
}
