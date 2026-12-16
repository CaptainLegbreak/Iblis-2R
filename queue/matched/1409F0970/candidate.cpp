// Releases the held block through its owner's free function (third entry of the owner's table) and clears it.
struct FreeTable_1409F0970
{
    void* pfnSlot0;
    void* pfnSlot1;
    void (*pfnFree)(FreeTable_1409F0970* pTable, void* pMemory);   // 0x10
};

struct Holder_1409F0970
{
    FreeTable_1409F0970* pTable;   // 0x00
    void* pMemory;                 // 0x08
};

// 0x00000001409F0970
void sub_00000001409F0970(Holder_1409F0970* pHolder)
{
    void* pMemory = pHolder->pMemory;
    FreeTable_1409F0970* pTable = pHolder->pTable;
    if (pMemory)
        pTable->pfnFree(pTable, pMemory);
    pHolder->pMemory = 0;
}
