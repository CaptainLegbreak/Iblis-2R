int sub_0000000140BA0390(void* pContext, unsigned char* pOut, unsigned long long nSize);   // 0x0000000140BA0390

// Fills a string of nLength - 1 hex digits (an odd length below 0x100, counting the terminator) from fresh bytes;
// 0x2B when the length is not allowed.
// 0x0000000140BA04F0
int sub_0000000140BA04F0(void* pContext, char* szOut, unsigned long long nLength)
{
    unsigned char aBytes[0x80];
    unsigned char* pByte = aBytes;
    unsigned long long nDigits = nLength;
    int nResult;
    if ((nLength & ~1ull) < 0x100 && (nLength & 1))
    {
        --nDigits;
        nResult = sub_0000000140BA0390(pContext, aBytes, nDigits >> 1);
        if (!nResult)
        {
            for (; nDigits; nDigits -= 2)
            {
                unsigned int nByte = *pByte++;
                szOut[0] = "0123456789abcdef"[nByte >> 4];
                szOut[1] = "0123456789abcdef"[nByte & 0xF];
                szOut += 2;
            }
            *szOut = 0;
            nResult = 0;
        }
    }
    else
    {
        nResult = 0x2B;
    }
    return nResult;
}
