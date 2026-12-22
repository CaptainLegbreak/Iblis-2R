// Base64 decode: needs a length that is a multiple of four and room for three bytes per four characters; '=' padding
// ends the input. *pOutSize comes in as the room and goes out as the bytes written. Fails on a character outside
// the alphabet.
extern const unsigned char g_00000001416D32C0[256];   // 0x00000001416D32C0

// 0x00000001412CC290
bool sub_00000001412CC290(unsigned char* pOut, unsigned long long* pOutSize, const unsigned char* pIn, unsigned long long nIn)
{
    if (nIn & 3)
        return false;
    if (*pOutSize < nIn * 3 / 4)
        return false;
    unsigned long long nWritten = 0;
    *pOutSize = nWritten;
    while (nIn >= 4)
    {
        unsigned char a = g_00000001416D32C0[pIn[0]];
        if (a == 0xFF)
            return false;
        unsigned char b = g_00000001416D32C0[pIn[1]];
        if (b == 0xFF)
            return false;
        unsigned int nValue = ((a << 6) | b) << 12;
        if (pIn[2] == '=')
        {
            if (pIn[3] != '=')
                return false;
            pOut[0] = (unsigned char)(nValue >> 16);
            *pOutSize = nWritten + 1;
            return true;
        }
        unsigned char c = g_00000001416D32C0[pIn[2]];
        if (c == 0xFF)
            return false;
        nValue |= c << 6;
        if (pIn[3] == '=')
        {
            *pOut++ = (unsigned char)(nValue >> 16);
            *pOut++ = (unsigned char)(nValue >> 8);
            *pOutSize = nWritten + 2;
            return true;
        }
        unsigned char d = g_00000001416D32C0[pIn[3]];
        if (d == 0xFF)
            return false;
        nValue |= d;
        nWritten = (*pOutSize += 3);
        pOut[0] = (unsigned char)(nValue >> 16);
        pOut[1] = (unsigned char)(nValue >> 8);
        pOut[2] = (unsigned char)nValue;
        pIn += 4;
        nIn -= 4;
        pOut += 3;
    }
    return true;
}
