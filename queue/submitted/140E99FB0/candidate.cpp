// Splits a slot pointer into its 256-byte block and slot number, then forwards everything else unchanged.
struct Slot_0000000140E99FB0
{
    char unk0x00[0x10];
};

void sub_0000000140E99BB0(void* p1, void* p2, void* p3, void* p4, Slot_0000000140E99FB0* pBlock, int nSlot, int nA, int nB, int nC);   // 0x0000000140E99BB0

// 0x0000000140E99FB0
void sub_0000000140E99FB0(void* p1, void* p2, void* p3, void* p4, Slot_0000000140E99FB0* pSlot, int n6, int nUnused7, int nUnused8, int n9, int n10)
{
    Slot_0000000140E99FB0* pBlock = (Slot_0000000140E99FB0*)((unsigned long long)pSlot & ~0xFFull);
    sub_0000000140E99BB0(p1, p2, p3, p4, pBlock, (int)(pSlot - pBlock), n6, n9, n10);
}
