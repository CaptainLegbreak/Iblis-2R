// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Percent-decodes a URL component into a buffer: "%XY" becomes one byte; once the buffer is full the rest is only
// counted. Returns the number of decoded characters, or -1 when a '%' is not followed by two hex digits.
inline bool IsHexDigit_140B547E0(unsigned char c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

inline unsigned char HexValue_140B547E0(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return 0;
}

// 0x0000000140B547E0
unsigned long long sub_0000000140B547E0(unsigned char* pOut, unsigned long long nOutSize, const unsigned char* pIn, unsigned long long nInLength)
{
    unsigned long long nOut = 0;
    bool bFull = false;
    unsigned long long nDecoded = 0;
    for (unsigned long long i = 0; i < nInLength; ++nDecoded, ++i)
    {
        const unsigned char c = pIn[i];
        if (nOut >= nOutSize)
            bFull = true;
        if (c == '%')
        {
            const unsigned char cHigh = pIn[i + 1];
            if (!IsHexDigit_140B547E0(cHigh))
                return (unsigned long long)-1;
            const unsigned char cLow = pIn[i + 2];
            if (!IsHexDigit_140B547E0(cLow))
                return (unsigned long long)-1;
            if (!bFull)
            {
                const unsigned char nHigh = HexValue_140B547E0(cHigh);
                const unsigned char nLow = HexValue_140B547E0(cLow);
                pOut[nOut++] = (unsigned char)(nHigh * 16 + nLow);
            }
            i += 2;
        }
        else if (!bFull)
        {
            pOut[nOut++] = c;
        }
    }
    return nDecoded;
}
