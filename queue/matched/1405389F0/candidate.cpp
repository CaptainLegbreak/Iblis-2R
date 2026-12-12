struct D2Stack1405389F0Strc
{
    char pad0x00[0x38];
    long long* pSlots;                  // 0x38
    long long* pTop;                    // 0x40
};

// Pops the top value of the stack into the given slot.
// 0x00000001405389F0
void sub_00000001405389F0(D2Stack1405389F0Strc* pStack, long long nSlot)
{
    pStack->pSlots[nSlot] = pStack->pTop[-1];
    --pStack->pTop;
}
