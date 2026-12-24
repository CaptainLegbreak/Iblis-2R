// 0x000000014096A830
int sub_000000014096A830(const unsigned char* pData, const unsigned char* pEnd)
{
    int nByte = pData[0];
    if (nByte == 28)
    {
        if (pData + 3 > pEnd)
            return 0;
        return (short)(pData[1] << 8) | pData[2];
    }
    if (nByte == 29)
    {
        if (pData + 5 > pEnd)
            return 0;
        return (((pData[1] << 8 | pData[2]) << 8 | pData[3]) << 8) | pData[4];
    }
    if (nByte < 247)
        return nByte - 139;
    if (nByte < 251)
    {
        if (pData + 2 > pEnd)
            return 0;
        return (nByte - 247) * 256 + pData[1] + 108;
    }
    if (pData + 2 > pEnd)
        return 0;
    return 64148 - (int)((unsigned int)nByte << 8) - pData[1];
}
