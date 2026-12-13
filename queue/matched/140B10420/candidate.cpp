struct sub_0000000140B10420_Stack
{
    unsigned char aUnknown00[0x60];
    unsigned short* pData;
    int nCapacity;
    int nCount;   // entries fill pData from the end down
};

bool sub_0000000140B102F0(sub_0000000140B10420_Stack* pStack, int nCount);   // 0x0000000140B102F0

// 0x0000000140B10420
int sub_0000000140B10420(sub_0000000140B10420_Stack* pStack, int nValue)
{
    int nCount = pStack->nCount + 1;
    if (sub_0000000140B102F0(pStack, nCount))
    {
        pStack->nCount = nCount;
        pStack->pData[pStack->nCapacity - nCount] = static_cast<unsigned short>(nValue);
    }
    return pStack->nCount;
}
