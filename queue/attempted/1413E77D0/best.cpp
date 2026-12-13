struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_00000001418084C8[];   // 0x00000001418084C8
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
struct sub_00000001413E77D0_Obj { void* pVtbl; void* pData; char pad[8]; long long nCapacity; };

// 0x00000001413E77D0
void sub_00000001413E77D0(sub_00000001413E77D0_Obj* pThis)
{
    pThis->pVtbl = g_00000001418084C8;
    if (pThis->nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(pThis->pData);
    pThis->pVtbl = g_000000014176C5F0;
}
