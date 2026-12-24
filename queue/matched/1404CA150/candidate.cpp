struct D2Stack1404CA150Strc
{
    char pad0x00[0x38];
    long long* pSlots;                  // 0x38
    long long* pTop;                    // 0x40
};

// Pops the top value of the stack into the given slot.
// 0x00000001404CA150
void sub_00000001404CA150(D2Stack1404CA150Strc* pStack, long long nSlot)
{
    pStack->pSlots[nSlot] = pStack->pTop[-1];
    --pStack->pTop;
}
