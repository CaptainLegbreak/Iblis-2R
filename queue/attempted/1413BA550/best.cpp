struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_0000000141805248[];   // 0x0000000141805248
extern char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Buffer1413BA550
{
    void** pVtbl;              // 0x00
    void* pData;               // 0x08
    char unk0x10[0x08];
    long long nCapacity;       // 0x18
};

// 0x00000001413BA550
void sub_00000001413BA550(Buffer1413BA550* pThis)
{
    pThis->pVtbl = (void**)g_0000000141805248;
    long long nCapacity = *(volatile long long*)&pThis->nCapacity;
    if (nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    pThis->pVtbl = (void**)g_000000014176C5F0;
}
