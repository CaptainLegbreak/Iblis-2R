inline bool IsSpace(char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
inline unsigned int DigitValue(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    return -1;
}

// strtoul for 16-bit values: skips blanks, takes a sign and a base prefix, and stops at the first character that is no
// digit. An overflow gives 0xFFFF and sets *pOverflow.
// 0x0000000140BCE1B0
unsigned short sub_0000000140BCE1B0(const char* szText, const char** ppEnd, int nBase, bool* pOverflow)
{
    char c = *szText++;
    char cSign;
    while (IsSpace(cSign = c))
        c = *szText++;
    if (c == '-' || c == '+')
        c = *szText++;
    if (nBase == 0)
    {
        if (c == '0')
        {
            if (*szText == 'x' || *szText == 'X')
            {
                nBase = 16;
                c = szText[1];
                szText += 2;
            }
            else
                nBase = 8;
        }
        else
            nBase = 10;
    }
    else if (nBase == 16 && c == '0' && (*szText == 'x' || *szText == 'X'))
    {
        c = szText[1];
        szText += 2;
    }
    bool bOverflow = false;
    unsigned short nValue = 0;
    unsigned short nLimit = (unsigned short)(0xFFFFu / (unsigned short)nBase);
    unsigned int nLimitDigit = 0xFFFFu % (unsigned int)nBase;
    for (;;)
    {
        unsigned int nDigit = DigitValue(c);
        if (nDigit >= (unsigned int)nBase)
            break;
        if (nValue < nLimit || (nValue == nLimit && nDigit <= nLimitDigit))
            nValue = nValue * (unsigned short)nBase + nDigit;
        else
            bOverflow = true;
        c = *szText++;
    }
    if (ppEnd)
        *ppEnd = szText - 1;
    if (bOverflow)
        nValue = 0xFFFF;
    if (pOverflow)
        *pOverflow = bOverflow;
    if (cSign == '-' && !bOverflow)
        nValue = -nValue;
    return nValue;
}
