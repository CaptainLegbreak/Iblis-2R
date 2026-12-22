// Whether every bit from nFirst up to (not including) nLast is set, bits counted from the top of each byte.
// 0x0000000140B3C760
bool sub_0000000140B3C760(const unsigned char* pBits, unsigned long long nFirst, unsigned long long nLast)
{ unsigned long long& l_nLast = nLast;
    if (l_nLast - nFirst < 8)
    {
        for (unsigned long long i = nFirst; i < l_nLast; ++i)
        {
            if (!(pBits[i >> 3] & (0x80 >> (i & 7))))
                return false;
        }
        return true;
    }
    unsigned long long nFirstByte = nFirst >> 3;
    unsigned char nFirstMask = (unsigned char)(0xFF >> (nFirst & 7));
    unsigned long long nLastByte = l_nLast >> 3;
    if ((pBits[nFirstByte] & nFirstMask) != nFirstMask)
        return false;
    const unsigned char* p = &pBits[nFirstByte + 1];
    const unsigned char* pEnd = p + (nLastByte - 1 - nFirstByte);
    for (; p < pEnd; ++p)
    {
        if (*p != 0xFF)
            return false;
    }
    if (l_nLast & 7)
    {
        unsigned char nLastMask = (unsigned char)(0xFF << (8 - (l_nLast & 7)));
        if ((pBits[nLastByte] & nLastMask) != nLastMask)
            return false;
    }
    return true;
}
