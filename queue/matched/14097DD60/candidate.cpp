// Releases the held block through its owner's free function (third entry of the owner's table) and clears it.
struct FreeTable_14097DD60
{
    void* pfnSlot0;
    void* pfnSlot1;
    void (*pfnFree)(FreeTable_14097DD60* pTable, void* pMemory);   // 0x10
};

struct Holder_14097DD60
{
    FreeTable_14097DD60* pTable;   // 0x00
    void* pMemory;                 // 0x08
};

// 0x000000014097DD60
void sub_000000014097DD60(Holder_14097DD60* pHolder)
{
    void* pMemory = pHolder->pMemory;
    FreeTable_14097DD60* pTable = pHolder->pTable;
    if (pMemory)
        pTable->pfnFree(pTable, pMemory);
    pHolder->pMemory = 0;
}
