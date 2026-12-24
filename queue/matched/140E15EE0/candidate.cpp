// Splits a slot pointer into its 256-byte block and slot number, then forwards everything else unchanged.
struct Slot_0000000140E15EE0
{
    char unk0x00[0x10];
};

void sub_0000000140E15A40(void* p1, void* p2, void* p3, void* p4, Slot_0000000140E15EE0* pBlock, int nSlot, int nA, int nB, int nC);   // 0x0000000140E15A40

// 0x0000000140E15EE0
void sub_0000000140E15EE0(void* p1, void* p2, void* p3, void* p4, int nUnused5, int nUnused6, Slot_0000000140E15EE0* pSlot, int n8, int n9, int n10)
{
    Slot_0000000140E15EE0* pBlock = (Slot_0000000140E15EE0*)((unsigned long long)pSlot & ~0xFFull);
    sub_0000000140E15A40(p1, p2, p3, p4, pBlock, (int)(pSlot - pBlock), n8, n9, n10);
}
