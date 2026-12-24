struct Stack_1405093B0 { char pad[0x38]; short* pBase; short* pTop; };

// 0x00000001405093B0
void sub_00000001405093B0(Stack_1405093B0* pThis, unsigned long long nIndex)
{
    pThis->pBase[nIndex] = pThis->pTop[-1];
    --pThis->pTop;
}
