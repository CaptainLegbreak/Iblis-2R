struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D490)(void* pMemory);
extern FreeHook_14076D490 g_0000000141EF86A0;   // 0x0000000141EF86A0

struct Entry_1407915F0
{
    void* pMemory;                          // 0x00
    int nSize;                              // 0x08
    bool bHeap;                             // 0x0C
};

struct Stack_1407915F0
{
    char unk0x00[0x08];
    int nUsed;                              // 0x08
    int nTotal;                             // 0x0C
    char unk0x10[0x08];
    Entry_1407915F0* pEntries;              // 0x18
    int nEntries;                           // 0x20
};

// Pops the last allocation of the stack: memory from the heap is freed (through the hook at 0x141EF86A0 when set),
// otherwise its size comes off the used count at 0x08; its size always comes off the total at 0x0C.
// 0x00000001407915F0
void sub_00000001407915F0(Stack_1407915F0* pStack, void* pMemory)
{
    Entry_1407915F0* pEntry = &pStack->pEntries[pStack->nEntries - 1];
    if (pEntry->bHeap)
    {
        if (g_0000000141EF86A0)
            g_0000000141EF86A0(pMemory);
        else
            sub_0000000140BB4BD0()->Free(pMemory);
    }
    else
        pStack->nUsed -= pEntry->nSize;
    pStack->nTotal -= pEntry->nSize;
    --pStack->nEntries;
}
