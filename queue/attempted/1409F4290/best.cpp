// Rewrites a buffer in place with a 16-bit running key: each output byte is the input byte XORed with the key's high
// byte, and the key then advances from the input byte (multiplier 52845, increment 22719).
// 0x00000001409F4290
void sub_00000001409F4290(unsigned char* pData, unsigned long long nSize, unsigned short nKey)
{
    unsigned char* pEnd = pData + nSize;
    if (pData >= pEnd)
        return;
    unsigned long long nCount = nSize;
    if (nCount > (unsigned int)(pEnd - pData))
        nCount = (unsigned int)(pEnd - pData);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        int nByte = pData[i];
        int nSeed = nKey;
        pData[i] = (unsigned char)(nByte ^ (nSeed >> 8));
        nKey = (unsigned short)((nByte + nSeed) * 52845 + 22719);
    }
}
