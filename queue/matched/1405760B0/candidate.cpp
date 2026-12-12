struct D2Stack1405760B0Strc
{
    char pad0x00[0x38];
    char* pBase;                        // 0x38
    char* pTop;                         // 0x40
};

// Pops the top byte into slot nIndex.
// 0x00000001405760B0
void sub_00000001405760B0(D2Stack1405760B0Strc* pStack, long long nIndex)
{
    pStack->pBase[nIndex] = pStack->pTop[-1];
    --pStack->pTop;
}
