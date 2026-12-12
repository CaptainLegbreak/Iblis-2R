struct D2FloatStackStrc
{
    char unk0x00[0x38];
    float* pBase;                           // 0x38
    float* pTop;                            // 0x40
};

// 0x000000014054AE60
void sub_000000014054AE60(D2FloatStackStrc* pStack, __int64 nIndex)
{
    pStack->pBase[nIndex] = pStack->pTop[-1];
    pStack->pTop -= 1;
}
