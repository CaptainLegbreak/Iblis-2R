// Reads nCount bits starting at bit nBitPos, lowest bit first; when bSigned is set and the last bit read is 1,
// fills the remaining high bits with ones.
// 0x000000014153F3C0
unsigned sub_000000014153F3C0(const unsigned char* pData, int nBitPos, int nCount, bool bSigned)
{
    unsigned nResult = 0;
    unsigned nBit = 0;
    int i = 0;
    for (; i < nCount; ++i)
    {
        nBit = (pData[nBitPos / 8] >> (nBitPos % 8)) & 1;
        ++nBitPos;
        nResult |= nBit << i;
    }
    if (bSigned && nBit && i < 32)
    {
        for (; i < 32; ++i)
            nResult |= 1 << i;
    }
    return nResult;
}
