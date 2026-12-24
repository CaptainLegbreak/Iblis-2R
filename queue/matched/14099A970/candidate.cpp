// 0x000000014099A970
void sub_000000014099A970(char* pThis, unsigned int nIndex, int nValue)
{
    (*(int**)(pThis + 0x228))[nIndex] += nValue;
}
