// Base64-encodes a byte buffer with '=' padding. Fails when the output buffer is too
// small; otherwise stores the encoded length back through pOutLength.

// 0x0000000140B52C80
bool sub_0000000140B52C80(char* pOut, unsigned long long* pOutLength, const unsigned char* pIn, unsigned long long nInLength)
{
    if (*pOutLength < (nInLength + 2) / 3 * 4)
        return false;
    const char* szTable = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char* pStart = pOut;
    while (nInLength >= 3)
    {
        unsigned long long n = (((unsigned long long)pIn[0] << 8 | pIn[1]) << 8) | pIn[2];
        pIn += 3;
        pOut[0] = szTable[n >> 18];
        pOut[1] = szTable[(n >> 12) & 0x3F];
        pOut[2] = szTable[(n >> 6) & 0x3F];
        pOut[3] = szTable[n & 0x3F];
        pOut += 4;
        nInLength -= 3;
    }
    switch (nInLength)
    {
    case 1:
    {
        unsigned long long n = (unsigned long long)pIn[0] << 16;
        pOut[0] = szTable[n >> 18];
        pOut[1] = szTable[(n >> 12) & 0x3F];
        pOut[2] = '=';
        pOut[3] = '=';
        pOut += 4;
        break;
    }
    case 2:
    {
        unsigned long long n = ((unsigned long long)pIn[0] << 8 | pIn[1]) << 8;
        pOut[0] = szTable[n >> 18];
        pOut[1] = szTable[(n >> 12) & 0x3F];
        pOut[3] = '=';
        pOut[2] = szTable[(n >> 6) & 0x3F];
        pOut += 4;
        break;
    }
    }
    *pOutLength = pOut - pStart;
    return true;
}
