unsigned char sub_0000000140393590(unsigned char nType, void* pFirst, int nValue, void* pSecond);   // 0x0000000140393590
unsigned char sub_00000001403AEE60(unsigned char nType, void* pFirst, int nValue, void* pSecond);   // 0x00000001403AEE60

// Tries the first handler and falls back to the second when it declines.
// 0x0000000140393720
unsigned char sub_0000000140393720(unsigned char nType, void* pFirst, int nValue, void* pSecond)
{
    unsigned char nResult = sub_0000000140393590(nType, pFirst, nValue, pSecond);
    if (nResult)
        return nResult;
    return sub_00000001403AEE60(nType, pFirst, nValue, pSecond);
}
