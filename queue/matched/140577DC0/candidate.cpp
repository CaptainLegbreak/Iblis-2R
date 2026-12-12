struct Stack_140577DC0 { char pad[0x38]; short* pBase; short* pTop; };

// 0x0000000140577DC0
void sub_0000000140577DC0(Stack_140577DC0* pThis, unsigned long long nIndex)
{
    pThis->pBase[nIndex] = pThis->pTop[-1];
    --pThis->pTop;
}
