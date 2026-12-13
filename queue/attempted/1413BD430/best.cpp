// Destructor: releases the buffer to the default allocator when the capacity at +0x18 is not negative (not borrowed), then drops to the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_00000001417FB418[];   // 0x00000001417FB418
extern char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Buffer1413BD430
{
    void** pVtbl;              // 0x00
    void* pData;               // 0x08
    char unk0x10[0x08];
    long long nCapacity;       // 0x18
};

// 0x00000001413BD430
void sub_00000001413BD430(Buffer1413BD430* pThis)
{
    pThis->pVtbl = (void**)g_00000001417FB418;
    if (pThis->nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(pThis->pData);
    pThis->pVtbl = (void**)g_000000014176C5F0;
}
