extern const unsigned char g_00000001417892F0[256];   // 0x00000001417892F0

// Decodes base64 text into a buffer; fails on bad characters, a length that is not a multiple of 4 or a small buffer.
// 0x0000000140BCD190
bool sub_0000000140BCD190(unsigned char* pOut, unsigned long long* pOutSize, const unsigned char* pIn, unsigned long long nInLength)
{
    const unsigned char* pTable = g_00000001417892F0;
    unsigned char* p = pOut;
    if (nInLength & 3)
        return false;
    if (*pOutSize < nInLength * 3 / 4)
        return false;
    while (nInLength >= 4)
    {
        unsigned char a = pTable[pIn[0]];
        if (a == 0xFF)
            return false;
        unsigned char b = pTable[pIn[1]];
        if (b == 0xFF)
            return false;
        unsigned int nValue = ((a << 6) | b) << 12;
        if (pIn[2] == '=')
        {
            if (pIn[3] != '=')
                return false;
            *p++ = (unsigned char)(nValue >> 16);
            break;
        }
        unsigned char c = pTable[pIn[2]];
        if (c == 0xFF)
            return false;
        nValue |= c << 6;
        if (pIn[3] == '=')
        {
            *p++ = (unsigned char)(nValue >> 16);
            *p++ = (unsigned char)(nValue >> 8);
            break;
        }
        unsigned char d = pTable[pIn[3]];
        if (d == 0xFF)
            return false;
        nValue |= d;
        pIn += 4;
        nInLength -= 4;
        *p++ = (unsigned char)(nValue >> 16);
        *p++ = (unsigned char)(nValue >> 8);
        *p++ = (unsigned char)nValue;
    }
    *pOutSize = p - pOut;
    return true;
}
