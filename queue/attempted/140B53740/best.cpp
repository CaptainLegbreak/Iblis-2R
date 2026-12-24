// Parses a signed 64-bit integer in the given base (0 = detect 0x / 0 prefixes), skipping
// leading whitespace. Reports where parsing stopped and whether the value overflowed;
// an overflowing value is clamped to the limit for its sign.

// 0x0000000140B53740
long long sub_0000000140B53740(const char* szText, const char** ppEnd, unsigned int nBase, bool* pOverflow)
{
    const char* p = szText;
    char c = *p++;
    char nSign;
    while (nSign = c, c == ' ' || (unsigned char)(c - 9) <= 4)
        c = *p++;
    if (c == '+' || c == '-')
        c = *p++;
    if (nBase == 0)
    {
        if (c == '0')
        {
            if ((*p == 'x' || *p == 'X'))
            {
                nBase = 16;
                c = p[1];
                p += 2;
            }
            else
                nBase = 8;
        }
        else
            nBase = 10;
    }
    else if (nBase == 16 && c == '0' && (*p == 'x' || *p == 'X'))
    {
        c = p[1];
        p += 2;
    }

    bool bOverflow = false;
    unsigned long long nValue = 0;
    for (;;)
    {
        unsigned int nDigit;
        if ((unsigned char)(c - '0') <= 9)
            nDigit = c - '0';
        else if ((unsigned char)(c - 'a') <= 25)
            nDigit = c - 'a' + 10;
        else if ((unsigned char)(c - 'A') <= 25)
            nDigit = c - 'A' + 10;
        else
            nDigit = 0xFFFFFFFF;
        if (nDigit >= nBase)
            break;
        c = *p++;
        long long nPrevious = (long long)nValue;
        nValue = nValue * nBase + nDigit;
        bOverflow = (long long)nValue < nPrevious ? true : bOverflow;
    }
    if (ppEnd)
        *ppEnd = p - 1;
    if (bOverflow)
    {
        unsigned long long nLimit = 0x7FFFFFFFFFFFFFFFull + (nSign == '-');
        if (nValue == nLimit)
            bOverflow = false;
        nValue = nLimit;
    }
    if (pOverflow)
        *pOverflow = bOverflow;
    if (nSign == '-' && !bOverflow)
        nValue = 0 - nValue;
    return (long long)nValue;
}
