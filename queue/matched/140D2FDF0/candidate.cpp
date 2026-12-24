// 0x0000000140D2FDF0
int sub_0000000140D2FDF0(char* pThis, unsigned int nValue)
{
    unsigned int nMax = *(unsigned int*)(pThis + 0x2C);
    *(unsigned int*)(pThis + 0x20C) = nValue > nMax ? nMax : nValue;
    return 0;
}
