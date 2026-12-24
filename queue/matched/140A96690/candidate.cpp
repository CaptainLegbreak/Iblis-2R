struct sub_0000000140A96690_Stack
{
    unsigned char aUnknown00[0x60];
    unsigned short* pData;
    int nCapacity;
    int nCount;   // entries fill pData from the end down
};

bool sub_0000000140A96560(sub_0000000140A96690_Stack* pStack, int nCount);   // 0x0000000140A96560

// 0x0000000140A96690
int sub_0000000140A96690(sub_0000000140A96690_Stack* pStack, int nValue)
{
    int nCount = pStack->nCount + 1;
    if (sub_0000000140A96560(pStack, nCount))
    {
        pStack->nCount = nCount;
        pStack->pData[pStack->nCapacity - nCount] = static_cast<unsigned short>(nValue);
    }
    return pStack->nCount;
}
