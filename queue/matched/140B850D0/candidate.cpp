// Frees a 256-slot table: the block at +0x800, each slot's entry, then the table itself.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
struct Node_140B85040;
void sub_0000000140B85040(Node_140B85040* pNode);   // 0x0000000140B85040

struct Table140B850D0
{
    void* apSlots[0x100];       // 0x000
    void* pExtra;               // 0x800
};

// 0x0000000140B850D0
void sub_0000000140B850D0(Table140B850D0* pTable)
{
    if (!pTable)
        return;
    gpfn_0000000141997548(pTable->pExtra);
    for (unsigned int i = 0; i < 0x100; ++i)
        sub_0000000140B85040((Node_140B85040*)pTable->apSlots[i]);
    gpfn_0000000141997548(pTable);
}
