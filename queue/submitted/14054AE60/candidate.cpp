extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2FloatStackStrc
{
    char unk0x00[0x38];
    float* pBase;                           // 0x38
    float* pTop;                            // 0x40
};

// 0x000000014054AE60
void sub_000000014054AE60(D2FloatStackStrc* pStack, __int64 nIndex)
{
    // non-original: volatile read, keeps the value in a floating-point register as in the original
    const float fValue = *(float const volatile*)&pStack->pTop[-1];
    pStack->pBase[nIndex] = fValue;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    pStack->pTop -= 1;
}
