// 0x000000014099A8E0
void sub_000000014099A8E0(char* pThis, unsigned int nIndex, int nValue)
{
    (*(int**)(pThis + 0x228))[nIndex] = nValue;
}
