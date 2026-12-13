struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_0000000141808408[];   // 0x0000000141808408
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
struct sub_00000001413E68E0_Obj { void* pVtbl; void* pData; char pad[8]; long long nCapacity; };

// 0x00000001413E68E0
void sub_00000001413E68E0(sub_00000001413E68E0_Obj* pThis)
{
    *(void* volatile*)&pThis->pVtbl = g_0000000141808408;
    if (*(volatile long long*)&pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pThis->pVtbl = g_000000014176C5F0;
}
