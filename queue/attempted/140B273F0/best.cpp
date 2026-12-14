// 0x0000000140B273F0  updates a value through sub_0000000140B264A0 (variant 1); the mode picks a size code; returns whether it did not grow

unsigned int sub_0000000140B264A0(void* pContext, unsigned int nValue, void* pData, int nCount, int nVariant, unsigned char nSizeCode);   // 0x0000000140B264A0

static inline unsigned char GetSizeCode(int nMode, int* pWidth)
{
    switch (nMode)
    {
    case 1:
    case 2:
        *pWidth = 6;
        return 4;
    case 3:
        *pWidth = 8;
        return 6;
    default:
        *pWidth = 7;
        return 5;
    }
}

// 0x0000000140B273F0
int sub_0000000140B273F0(void* pContext, unsigned int* pValue, void* pData, int nCount, int* pWidth, int nMode)
{
    unsigned char nSizeCode = GetSizeCode(nMode, pWidth);
    unsigned int nOld = *pValue;
    *pValue = sub_0000000140B264A0(pContext, nOld, pData, nCount, 1, nSizeCode);
    return *pValue <= nOld;
}
