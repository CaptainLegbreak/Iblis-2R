struct D2UnknownStrc
{
    unsigned int nCount;                    // 0x00
    int* pValues;                           // 0x08
    char unk0x10[0x18 - 0x10];
    unsigned int nStart;                    // 0x18
};

// 0x0000000140B29FD0
int sub_0000000140B29FD0(D2UnknownStrc* pThis, unsigned int nIndex)
{
    const unsigned int nPosition = pThis->nStart + nIndex;
    if (nPosition < pThis->nCount)
        return pThis->pValues[nPosition];
    return 0;
}
