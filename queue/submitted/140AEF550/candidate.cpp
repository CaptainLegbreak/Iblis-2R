// 0x0000000140AEF550
int sub_0000000140AEF550(char* pThis, int nIndex)
{
    int* pValues = *(int**)(pThis + 0x18);
    return pValues[nIndex * 2 + 1] - 1;
}
