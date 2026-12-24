struct D2Stack140506170Strc
{
    char pad0x00[0x38];
    int* pBase;                         // 0x38
    int* pTop;                          // 0x40
};

// Pops the top value into slot nIndex.
// 0x0000000140506170
void sub_0000000140506170(D2Stack140506170Strc* pStack, long long nIndex)
{
    pStack->pBase[nIndex] = pStack->pTop[-1];
    --pStack->pTop;
}
