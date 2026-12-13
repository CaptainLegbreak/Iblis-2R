// 0x0000000140DB40C0
int sub_0000000140DB40C0(char* pThis, unsigned int nValue)
{
    unsigned int nMax = *(unsigned int*)(pThis + 0x2C);
    *(unsigned int*)(pThis + 0x20C) = nValue > nMax ? nMax : nValue;
    return 0;
}
