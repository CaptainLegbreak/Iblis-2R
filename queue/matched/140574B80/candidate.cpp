struct D2Stack140574B80Strc
{
    char pad0x00[0x38];
    int* pBase;                         // 0x38
    int* pTop;                          // 0x40
};

// Pops the top value into slot nIndex.
// 0x0000000140574B80
void sub_0000000140574B80(D2Stack140574B80Strc* pStack, long long nIndex)
{
    pStack->pBase[nIndex] = pStack->pTop[-1];
    --pStack->pTop;
}
