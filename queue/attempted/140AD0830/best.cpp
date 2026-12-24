// Reads an unsigned value from the text between *ppText and pEnd: skips white space, checks that the digits end at white
// space, a comma, a closing brace or the end, and parses them. Returns false on any other text; an empty value is fine.
inline bool IsSpace_140AD0830(unsigned char c)
{
    return c == ' ' || (unsigned char)(c - 9) <= 4;
}

inline unsigned int ParseUnsigned_140AD0830(const char* p)
{
    unsigned char c = *p++;
    unsigned char cSign = c;
    while (c == ' ' || (unsigned char)(c - 9) <= 4)
    {
        c = *p++;
        cSign = c;
    }
    if (c == '+' || c == '-')
        c = *p++;
    unsigned int nBase;
    if (c == '0')
    {
        if (*p == 'x' || *p == 'X')
        {
            c = p[1];
            nBase = 16;
            p += 2;
        }
        else
        {
            nBase = 8;
        }
    }
    else
    {
        nBase = 10;
    }
    bool bOverflow = false;
    unsigned int nValue = 0;
    unsigned int nLimit = 0xFFFFFFFF / nBase;
    unsigned int nLastDigit = 0xFFFFFFFF % nBase;
    for (;;)
    {
        unsigned int nDigit;
        if ((unsigned char)(c - '0') <= 9)
            nDigit = (char)c - '0';
        else if ((unsigned char)(c - 'a') <= 25)
            nDigit = (char)c - 'a' + 10;
        else if ((unsigned char)(c - 'A') <= 25)
            nDigit = (char)c - 'A' + 10;
        else
            nDigit = 0xFFFFFFFF;
        if (nDigit >= nBase)
            break;
        if (nValue < nLimit || (nValue == nLimit && nDigit <= nLastDigit))
            nValue = nValue * nBase + nDigit;
        else
            bOverflow = true;
        c = *p++;
    }
    if (bOverflow)
        nValue = 0xFFFFFFFF;
    if (cSign == '-' && !bOverflow)
        nValue = 0 - nValue;
    return nValue;
}

inline void SkipSpace_140AD0830(const char** ppText, const char* pEnd)
{
    while (*ppText < pEnd && IsSpace_140AD0830(**ppText))
        ++*ppText;
}

// 0x0000000140AD0830
bool sub_0000000140AD0830(const char** ppText, const char* pEnd, bool* pbFound, unsigned int* pValue)
{
    const char* pStart;
    unsigned char c;
    *pbFound = false;
    *pValue = 0;
    SkipSpace_140AD0830(ppText, pEnd);
    if (*ppText >= pEnd)
        goto Succeed;
    pStart = *ppText;
    while (*ppText < pEnd)
    {
        unsigned char c = **ppText;
        if ((unsigned char)(c - '0') > 9)
        {
            if (!IsSpace_140AD0830(c) && c != ',' && c != '}')
                goto Fail;
            break;
        }
        ++*ppText;
    }
    if (*ppText - pStart > 0)
    {
        *pValue = ParseUnsigned_140AD0830(pStart);
        *pbFound = true;
    }
    SkipSpace_140AD0830(ppText, pEnd);
    if (*ppText >= pEnd || **ppText == ',' || **ppText == '}')
        goto Succeed;
Fail:
    return false;
Succeed:
    return true;
}
