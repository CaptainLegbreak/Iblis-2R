// Frees a 256-slot table: the block at +0x800, each slot's entry, then the table itself.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
struct Node_140B0B0D0;
void sub_0000000140B0B0D0(Node_140B0B0D0* pNode);   // 0x0000000140B0B0D0

struct Table140B850D0
{
    void* apSlots[0x100];       // 0x000
    void* pExtra;               // 0x800
};

// 0x0000000140B0B160
void sub_0000000140B0B160(Table140B850D0* pTable)
{
    if (!pTable)
        return;
    gpfn_00000001418A86E8(pTable->pExtra);
    for (unsigned int i = 0; i < 0x100; ++i)
        sub_0000000140B0B0D0((Node_140B0B0D0*)pTable->apSlots[i]);
    gpfn_00000001418A86E8(pTable);
}
