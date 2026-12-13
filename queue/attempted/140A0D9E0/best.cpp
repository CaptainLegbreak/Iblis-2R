// Rounds a position moved by the offset and step down to a whole number of pages from the start, signed by the offset's direction.
struct Pager_0000000140A0D9E0
{
    char unk0x000[0x2C0];
    int nPageSize;   // 0x2C0
    int nStart;   // 0x2C4
    int nPosition;   // 0x2C8
};

// 0x0000000140A0D9E0
int sub_0000000140A0D9E0(Pager_0000000140A0D9E0* pThis, int nOffset, int nStep)
{
    int nSpan = pThis->nPosition - pThis->nStart;
    if (nOffset >= 0)
    {
        int nTarget = nSpan + nOffset + nStep;
        int nResult = nTarget - nTarget % pThis->nPageSize + pThis->nStart;
        return nResult >= 0 ? nResult : pThis->nStart;
    }
    int nTarget = nSpan - nOffset + nStep;
    int nResult = nTarget % pThis->nPageSize - nTarget - pThis->nStart;
    if (nResult > 0)
    {
        return -pThis->nStart;
    }
    return nResult;
}
